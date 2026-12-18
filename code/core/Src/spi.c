#include "delay.h"
#include "gpio.h"
#include "spi.h"
#include "dma.h"
#include "main.h"
#include "stm32f103xb.h"
#include "stm32f1xx_ll_gpio.h"
#include "stm32f1xx_ll_spi.h"
#include "stm32f1xx_ll_bus.h"
#include "critical_section.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

/**
 * @addtogroup CORE_SPI
 * @{
 */

/**
 * @brief Неизменяемая часть настроек SPI2.
 * @details Лежит во Flash. Меняются только полярность, фаза и направление -
 *          их накладываем поверх шаблона на стеке.
 */
static const LL_SPI_InitTypeDef SPI2_InitTemplate = {
    .TransferDirection = LL_SPI_FULL_DUPLEX,
    .Mode = LL_SPI_MODE_MASTER,
    .DataWidth = LL_SPI_DATAWIDTH_8BIT,
    .ClockPolarity = LL_SPI_POLARITY_LOW,
    .ClockPhase = LL_SPI_PHASE_2EDGE,
    .NSS = LL_SPI_NSS_SOFT,

    // при SYSCLK=60МГц, baudrate=3.75МГц
    // при SYSCLK=50МГц, baudrate=3.25МГц
    .BaudRate = LL_SPI_BAUDRATEPRESCALER_DIV8,
    .BitOrder = LL_SPI_MSB_FIRST,
    .CRCCalculation = LL_SPI_CRCCALCULATION_DISABLE,
    .CRCPoly = 10
};

/**
 * @brief Настройки, в которых шина стоит между транзакциями.
 * @details Это настройки INA239: синхронный обмен с ним идёт без DMA и
 *          рассчитывает застать шину готовой.
 */
#define SPI2_DEFAULT_MODE (SPI01)

/** @brief Направление обмена по умолчанию. */
#define SPI2_DEFAULT_DIRECTION (SPI_FullDuplex)

/** @brief Текущий режим SPI. */
static uint8_t current_mode = (uint8_t)SPI2_DEFAULT_MODE;

/** @brief Текущее направление обмена. */
static uint8_t current_direction = (uint8_t)SPI2_DEFAULT_DIRECTION;

/** @brief Занята ли шина. */
static volatile bool captured = false;

/** @brief Устройство-владелец шины. */
static volatile SPIDevices holded_device = INA239;

/** @brief Флаг владельца, взводимый по завершении обмена. */
static volatile bool *signal = NULL;

/** @brief DMA закончил перекладывать байты. Сдвиговый регистр ещё может быть занят. */
static volatile bool xfer_done = false;

/** @brief Кто доводит текущий обмен до конца. */
static volatile SPI2_Release_Policy release_policy = SPI2_ReleaseInIsr;

/**
 * @brief Ограничитель на ожидание сдвигового регистра.
 * @details Один байт при SCK 3.75 МГц уходит примерно за 2.2 мкс, то есть
 *          около 130 тактов ядра. Берём с большим запасом, но конечным: в
 *          прошивке не должно остаться ни одного цикла без выхода.
 */
#define SPI2_BSY_GUARD (4000U)



/**
 * @brief Применить режим и направление
 * @param mode Какой режим CPOL/CPHA необходимо установить @ref SPI_Modes
 * @param direction Какое направление приёма/передачи необходимо установить @ref SPI_TransferDirection
 */
static void spi2_apply_config (SPI_Modes mode, SPI_TransferDirection direction) {
    if ((current_mode == (uint8_t)mode) && 
        (current_direction == (uint8_t)direction) && 
        LL_SPI_IsEnabled(SPI2)) {
        return;
    }

    current_mode = (uint8_t)mode;
    current_direction = (uint8_t)direction;

    LL_SPI_DeInit(SPI2);

    LL_SPI_InitTypeDef init = SPI2_InitTemplate;
    switch (mode) {
        case SPI00:
            init.ClockPolarity = LL_SPI_POLARITY_LOW;
            init.ClockPhase = LL_SPI_PHASE_1EDGE;
            break;
        case SPI01:
            init.ClockPolarity = LL_SPI_POLARITY_LOW;
            init.ClockPhase = LL_SPI_PHASE_2EDGE;
            break;
        case SPI10:
            init.ClockPolarity = LL_SPI_POLARITY_HIGH;
            init.ClockPhase = LL_SPI_PHASE_1EDGE;
            break;
        case SPI11:
            init.ClockPolarity = LL_SPI_POLARITY_HIGH;
            init.ClockPhase = LL_SPI_PHASE_2EDGE;
            break;
    }
    switch (direction) {
        case SPI_FullDuplex: init.TransferDirection = LL_SPI_FULL_DUPLEX; break;
        case SPI_HalfDuplex_RX: init.TransferDirection = LL_SPI_HALF_DUPLEX_RX; break;
        case SPI_HalfDuplex_TX: init.TransferDirection = LL_SPI_HALF_DUPLEX_TX; break;
    }

    if (LL_SPI_Init(SPI2, &init) == SUCCESS) {
        LL_SPI_Enable(SPI2);
    }
    return;
}

/** 
 * @brief Настроить шину под конкретное устройство
 * @param device Устройство, под которое требуется настроить шину SPI @ref SPIDevices
 * @note Если передать функции значение, не являющееся SPIDevices, 
 *       то функция настроит шину на SPI_Modes::SPI01 и SPI_TransferDirection::SPI_FullDuplex
 */
static void spi2_apply_device_config (SPIDevices device) {
    switch (device) {
        case LCD:
            spi2_apply_config(SPI00, SPI_HalfDuplex_TX);
            break;
        case INA239:
        default:
            spi2_apply_config(SPI2_DEFAULT_MODE, SPI2_DEFAULT_DIRECTION);
            break;
    }
    return;
}

/**
 * @brief Вычистить приёмник.
 * @details Байт, оставшийся от прерванного обмена, сдвинул бы следующий кадр:
 *          calc_get_raw_val() разбирает ответ INA239 по фиксированным индексам.
 */
static void spi2_drain_rx (void) {
    while (LL_SPI_IsActiveFlag_RXNE(SPI2)) {
        (void)LL_SPI_ReceiveData8(SPI2);
    }
    return;
}

bool SPI2_Init (void) {
    /* Включаем тактирование SPI2 */
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_SPI2);

    /**
        SPI2 GPIO Configuration
            PB13    ------> SPI2_SCK
            PB14    ------> SPI2_MISO
            PB15    ------> SPI2_MOSI
            PA15    ------> nCS_MON (PushPull)
            PB6     ------> nCS_LCD (OpenDrain)
    */

    LL_GPIO_InitTypeDef GPIO_InitStruct = { 0 };
    GPIO_InitStruct.Pin =  nCS_MON.pin;
    GPIO_InitStruct.Mode = LL_GPIO_MODE_OUTPUT;
    GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    if (LL_GPIO_Init(nCS_MON.port, &GPIO_InitStruct) != SUCCESS) {
        return false;
    }
    LL_GPIO_SetOutputPin(nCS_MON.port, nCS_MON.pin);

    GPIO_InitStruct.Pin = nCS_LCD.pin;
    GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_OPENDRAIN;
    if (LL_GPIO_Init(nCS_LCD.port, &GPIO_InitStruct) != SUCCESS) {
        return false;
    }
    LL_GPIO_SetOutputPin(nCS_LCD.port, nCS_LCD.pin);

    GPIO_InitStruct.Pin =  SPI2_SCK_GPIO_Pin | SPI2_MOSI_GPIO_Pin;
    GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
    GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    if (LL_GPIO_Init(SPI2_SCK_GPIO_Port, &GPIO_InitStruct) != SUCCESS) {
        return false;
    }

    GPIO_InitStruct.Pin = SPI2_MISO_GPIO_Pin;
    GPIO_InitStruct.Mode = LL_GPIO_MODE_INPUT;
    if (LL_GPIO_Init(SPI2_MISO_GPIO_Port, &GPIO_InitStruct) != SUCCESS) {
        return false;
    }

    /* Сразу выставляем режим по умолчанию и включаем шину */
    current_mode = (uint8_t)SPI2_DEFAULT_MODE;
    current_direction = (uint8_t)SPI2_DEFAULT_DIRECTION;
    LL_SPI_Disable(SPI2);
    spi2_apply_config(SPI2_DEFAULT_MODE, SPI2_DEFAULT_DIRECTION);
    return LL_SPI_IsEnabled(SPI2) ? true : false;
}



static SPIController_Status spi2_capture (SPIDevices requested_device);
static void spi2_release (void);
static SPIController_Status spi2_operate (const uint8_t *data, 
                                          const uint32_t datasize, 
                                          uint8_t *ans, 
                                          const uint32_t anssize, 
                                          const uint32_t timeout);
static void spi2_complete (void);
static void spi2_signalize (void);
static uint32_t spi2_get_last_signalize_time (void);
static bool spi2_is_busy (void);
static void spi2_set_signal (volatile bool *user_signal);
static SPIController_Status spi2_wait_done (uint32_t timeout_ms);

const SPIController_TypeDef spi2ctrl = {
    .capture = spi2_capture,
    .release = spi2_release,
    .operate = spi2_operate,
    .complete = spi2_complete,
    .signalize = spi2_signalize,
    .get_last_signalize_time = spi2_get_last_signalize_time,
    .set_signal = spi2_set_signal,
    .is_busy = spi2_is_busy,
    .wait_done = spi2_wait_done
};



/**
 * @brief Взять шину атомарно, не отбирая её у владельца.
 * @param requested_device устройство, под которое настраивается шина
 * @return SPIController_Status статус контроллера шины SPI
 * @retval SPIController_Status::SPICtrlStatus_Allow шина успешно захвачена
 * @retval SPIController_Status::SPICtrlStatus_Deny контроллер отклонил
 */
static SPIController_Status spi2_capture (SPIDevices requested_device) {
    /*
     * Проверка и установка флага - одной неделимой операцией. capture()
     * зовут и из главного цикла (экран), и из прерывания TIM3 (INA239);
     * без запрета прерываний оба могут решить, что владеют шиной.
     * PRIMASK сохраняем и восстанавливаем, чтобы вызов был безопасен и
     * изнутри обработчика.
     */
    enter_critsec();

    bool taken = captured;
    SPIDevices released_device = holded_device;
    if (!taken) {
        captured = true;
        holded_device = requested_device;
    }

    exit_critsec();

    if (taken) {
        return SPICtrlStatus_Deny;
    }

    /* Шина наша - отобрать её больше некому, настраиваем спокойно */
    xfer_done = false;
    spi2_drain_rx();
    spi2_apply_device_config(requested_device);
    return SPICtrlStatus_Allow;
}

/** @brief Отдать шину: снять CS, остановить DMA, вернуть режим по умолчанию. */
static void spi2_release (void) {
    /* Отпускать невзятую шину нечего: обработчики DMA зовут release()
     * безусловно, а прерывание может прийти и на уже свободную шину. */
    if (!captured) {
        return;
    }

    /*
     * Короткая страховка на случай, если сдвиговый регистр ещё занят.
     * Полноценное ожидание тут делать нельзя: release() зовут в том числе
     * обработчики DMA. Для полудуплексной передачи ожидание вынесено к
     * владельцу - в wait_done(), см. SPI2_Release_Policy.
     */
    for (uint32_t guard = SPI2_BSY_GUARD; guard && LL_SPI_IsActiveFlag_BSY(SPI2); guard--) {}

    switch (holded_device) {
        case INA239: 
            LL_GPIO_SetOutputPin(nCS_MON.port, nCS_MON.pin);
            DMA1_SPI2RX_Stop();
            DMA1_SPI2RX_DenyInterrupt();
            DMA1_SPI2RX_DeInit();
            DMA1_SPI2TX_Stop();
            DMA1_SPI2TX_DeInit();
            break;

        case LCD: 
            LL_GPIO_SetOutputPin(nCS_LCD.port, nCS_LCD.pin);
            DMA1_SPI2TX_Stop();
            DMA1_SPI2TX_DenyInterrupt();
            DMA1_SPI2TX_DeInit();
            break;

        default: break;
    }

    /*
     * Шину не выключаем. Возвращаем режим по умолчанию, чтобы синхронный
     * обмен с INA239 (он идёт без DMA и без capture-хозяина в лице operate)
     * всегда заставал её готовой.
     */
    spi2_drain_rx();
    spi2_apply_config(SPI2_DEFAULT_MODE, SPI2_DEFAULT_DIRECTION);

    signal = NULL;
    xfer_done = false;
    captured = false;
    return;
}

/**
 * @brief Запустить обмен по DMA
 * @param data указатель на данные для передачи
 * @param datasize число байт для передачи
 * @param ans указатель на буфер для приёма ответа
 * @param anssize размер буфера для приёма ответа
 * @param timeout не используется
 * @return SPIController_Status статус выполнения операции
 * @retval SPIController_Status::SPICtrlStatus_Allow DMA-запрос успешно передан
 * @retval SPIController_Status::SPICtrlStatus_Deny 
 *         - указатель на данные для передачи нулевой или имеет нулевую длину
 *         - указатель на буфер приёма нулевой или имеет нулевую длину
 *         - инициализация каналов 4 или 5 DMA контроллера завершилась с ошибкой
 *         - запуск DMA-трансфера завершился с ошибкой
 * @note функция должна вызываться только владельцем шины
 */
static SPIController_Status spi2_operate (const uint8_t *data, 
                                          const uint32_t datasize, 
                                          uint8_t *ans, 
                                          const uint32_t anssize, 
                                          const uint32_t timeout) {
    (void)timeout;

    if ((data == NULL) || (datasize == 0)) {
        return SPICtrlStatus_Deny;
    }

    switch (holded_device) {
        case INA239: {
            if ((ans == NULL) || (anssize == 0)) {
                return SPICtrlStatus_Deny;
            }
            /*
             * Полный дуплекс: последний ПРИНЯТЫЙ байт означает, что кадр уже
             * вытактован. Ждать нечего, шину отпускает сам обработчик DMA.
             */
            release_policy = SPI2_ReleaseInIsr;
            LL_GPIO_ResetOutputPin(nCS_MON.port, nCS_MON.pin);

            if (!DMA1_SPI2RX_Init((uint32_t)ans, anssize)) {
                return SPICtrlStatus_Deny;
            } 
            DMA1_SPI2RX_AllowInterrupt();
            if (!DMA1_SPI2RX_Start()) {
                DMA1_SPI2RX_DeInit();
                return SPICtrlStatus_Deny;
            }

            if (!DMA1_SPI2TX_Init((uint32_t)data, datasize)) {
                DMA1_SPI2RX_Stop();
                DMA1_SPI2RX_DenyInterrupt();
                DMA1_SPI2RX_DeInit();
                return SPICtrlStatus_Deny;
            }
            if (!DMA1_SPI2TX_Start()) {
                DMA1_SPI2RX_Stop();
                DMA1_SPI2RX_DenyInterrupt();
                DMA1_SPI2RX_DeInit();
                DMA1_SPI2TX_DeInit();
                return SPICtrlStatus_Deny;
            }
            return SPICtrlStatus_Allow;
        }

        case LCD: {
            /*
             * Полудуплекс на передачу: после прерывания DMA последний байт
             * ещё в сдвиговом регистре. Обработчик только отметит завершение,
             * а доведёт и отпустит шину владелец через wait_done().
             */
            release_policy = SPI2_ReleaseByOwner;
            LL_GPIO_ResetOutputPin(nCS_LCD.port, nCS_LCD.pin);

            if (!DMA1_SPI2TX_Init((uint32_t)data, datasize)) {
                return SPICtrlStatus_Deny;
            }
            DMA1_SPI2TX_AllowInterrupt();
            if (!DMA1_SPI2TX_Start()) {
                DMA1_SPI2TX_DeInit();
                return SPICtrlStatus_Deny;
            }
            return SPICtrlStatus_Allow;
        }

        default: return SPICtrlStatus_Deny;
    }
}

/** @brief Время последнего взведения флага, тактов. */
static volatile uint32_t last_signalize_time = 0;

/** @brief Взвести флаг владельца и запомнить время. */
static void spi2_signalize (void) {
    if (signal) {
        *signal = true;
        last_signalize_time = DWT->CYCCNT;
    }
    return;
}

/**
 * @brief Время последнего взведения флага.
 * @return uint32_t значение DWT->CYCCNT
 */
static uint32_t spi2_get_last_signalize_time (void) {
    return last_signalize_time;
}

/** @brief DMA выложил байты: отметить завершение и, если политика ::SPI2_ReleaseInIsr, отпустить шину. */
static void spi2_complete (void) {
    xfer_done = true;
    spi2_signalize();

    if (release_policy == SPI2_ReleaseInIsr) {
        spi2_release();
    }
    return;
}

/**
 * @brief Занята ли шина
 * @retval true если шина занята
 * @retval false если шина свободна
 */
static bool spi2_is_busy (void) {
    return captured;
}

/**
 * @brief Передать флаг, взводимый при завершении обмена.
 * @param user_signal флаг владельца
 */
static void spi2_set_signal (volatile bool *user_signal) {
    if (user_signal) {
        signal = user_signal;
    }
    return;
}

/**
 * @brief Дождаться конца обмена, довести его и отпустить шину
 * @param timeout_ms предельное время, мс
 * @return SPIController_Status статус выполнения операции
 * @retval SPIController_Status::SPICtrlStatus_Allow обмен завершён, CS поднят, шина освобождена
 * @retval SPIController_Status::SPICtrlStatus_Timeout 
 *         - DMA не выложил все байты в SPI за @c timeout_ms мс
 *         - SPI не вытактовал все байты за @c timeout_ms мс
 * @retval SPIController_Status::SPICtrlStatus_Deny не удалось создать задачу таймаута @ref delay_register_task()
 * @note Данная функция должна вызываться только из главного цикла
 */
static SPIController_Status spi2_wait_done (uint32_t timeout_ms) {
    uint8_t delay_id = 0;
    if (delay_register_task(&delay_id, timeout_ms, Millis)) {
        /* Ждём, пока DMA выложит все байты */
        while (!xfer_done) {
            if (!captured) {
                /* Шину уже отпустили за нас - обмен закончен */
                return SPICtrlStatus_Allow;
            }
            if (!delay_is_not_yet_expired(delay_id)) {
                spi2_release();
                return SPICtrlStatus_Timeout;
            }
        }

        /*
        * Теперь ждём, пока последний байт реально уйдёт из сдвигового регистра.
        * Это главный цикл, ждать здесь можно - в отличие от обработчика DMA,
        * который на это время заблокировал бы систему.
        */
        while (LL_SPI_IsActiveFlag_BSY(SPI2)) {
            if (!delay_is_not_yet_expired(delay_id)) {
                spi2_release();
                return SPICtrlStatus_Timeout;
            }
        }

        delay_unregister_task(delay_id);
        spi2_release();
        return SPICtrlStatus_Allow;
    } else {
        return SPICtrlStatus_Deny;
    }
}

/** @} */