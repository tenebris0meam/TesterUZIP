/**
 * @file pwr.c
 * @brief Функции управления питанием
 */
#include "pwr.h"
#include "critical_section.h"
#include "main.h"
#include "gpio.h"
#include "lcd.h"
#include "system_stm32f1xx.h"
#include "tim.h"
#include "stm32f103xb.h"
#include "stm32f1xx_ll_dma.h"
#include "stm32f1xx_ll_gpio.h"
#include "stm32f1xx_ll_bus.h"
#include "stm32f1xx_ll_pwr.h"
#include "stm32f1xx_ll_exti.h"
#include "stm32f1xx_ll_tim.h"

/**
 * @addtogroup CORE_PWR 
 * @{
 */

/* ------------------------------------------------------------------ */
/* Внутренние переменные                                              */
/* ------------------------------------------------------------------ */
/// @cond
volatile uint8_t cnt_minutes = 0;
/// @endcond
/* ------------------------------------------------------------------ */
/* Вспомогательные функции                                            */
/* ------------------------------------------------------------------ */

/**
 * @brief Настроить EXTI для указаного вывода МК
 * @details Вывод настраивается на триггер по спаду и включается внешнее прерывание линии
 * @param pin вывод @ref Pin_TypeDef
 * @retval true пин успешно сконфигурирован, как EXTI
 * @retval false если вывод указан неверно или при инициализации вывода, как EXTI, возникла ошибка
 */
static bool exti_config_pin (const Pin_TypeDef *pin) {
    uint32_t port_src;
    if (pin->port == GPIOA) {
        port_src = LL_GPIO_AF_EXTI_PORTA;
    } else if (pin->port == GPIOB) {
        port_src = LL_GPIO_AF_EXTI_PORTB;
    } else if (pin->port == GPIOC) {
        port_src = LL_GPIO_AF_EXTI_PORTC;
    } else { 
        // другие порты не используем
        return false; 
    }

    // Привязываем линию EXTI к нужному порту
    LL_GPIO_AF_SetEXTISource(port_src, Pin_Trans_Line(pin->pin));

    // Настраиваем линию на фронт (нажатие кнопки замыкает на GND → фронт)
    LL_EXTI_InitTypeDef exti_init = {0};
    exti_init.Line_0_31 = pin->pin;
    exti_init.LineCommand = ENABLE;
    exti_init.Mode = LL_EXTI_MODE_IT;
    exti_init.Trigger = LL_EXTI_TRIGGER_FALLING; // кнопки подтянуты к VCC, нажатие → 0
    if (LL_EXTI_Init(&exti_init) != SUCCESS) {
        return false;
    }

    // Разрешаем прерывание от линии EXTI в NVIC
    IRQn_Type irq;
    if (pin->pin == LL_GPIO_PIN_0) {
        irq = EXTI0_IRQn;
    } else if (pin->pin == LL_GPIO_PIN_1) {
        irq = EXTI1_IRQn;
    } else if (pin->pin == LL_GPIO_PIN_2) {
        irq = EXTI2_IRQn;
    } else if (pin->pin == LL_GPIO_PIN_3) {
        irq = EXTI3_IRQn;
    } else {
        // В pin->pin попало невалидное значение
        return false;
    }
    NVIC_SetPriority(irq, 15);
    NVIC_EnableIRQ(irq);
    return true;
}

/**
 * @brief Выключить дисплей 
 * @note datasheet NT75451 стр.26, п.1
 */
static void lcd_display_off (void) {
    lcd_command(0xAE); 
    return;
}

/**
 * @brief Включить дисплей 
 * @note datasheet NT75451 стр.26, п.1
 */
static void lcd_display_on (void) {
    lcd_command(0xAF);
    return;
}

/**
 * @brief Отключить тактирование периферии для входа в сон
 * @details Отключается тактирование для: 
 *          - `AFIO`
 *          - `GPIOA`, `GPIOB`
 *          - `TIM1`, `TIM2`, `TIM3`, `TIM4`
 *          - `SPI2`
 *          - `DMA1`
 */
static void disable_peripherals (void) {
    LL_APB2_GRP1_DisableClock(LL_APB2_GRP1_PERIPH_AFIO);
    LL_APB2_GRP1_DisableClock(LL_APB2_GRP1_PERIPH_GPIOA);
    LL_APB2_GRP1_DisableClock(LL_APB2_GRP1_PERIPH_GPIOB);
    LL_APB2_GRP1_DisableClock(LL_APB2_GRP1_PERIPH_TIM1);
    LL_APB1_GRP1_DisableClock(LL_APB1_GRP1_PERIPH_TIM2);
    LL_APB1_GRP1_DisableClock(LL_APB1_GRP1_PERIPH_TIM3);
    LL_APB1_GRP1_DisableClock(LL_APB1_GRP1_PERIPH_TIM4);
    LL_APB1_GRP1_DisableClock(LL_APB1_GRP1_PERIPH_SPI2);
    LL_AHB1_GRP1_DisableClock(LL_AHB1_GRP1_PERIPH_DMA1);
    return;
}

/**
 * @brief Восстановить тактирование периферии после пробуждения
 * @details Включается тактирование для: 
 *          - `AFIO`
 *          - `GPIOB` (`GPIOA` включается в `enter_stop_mode()`)
 *          - `TIM1`, `TIM2`, `TIM3`, `TIM4`
 *          - `SPI2`
 *          - `DMA1`
 */
static void enable_peripherals (void) {
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_AFIO);
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_GPIOB);
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_TIM1);
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM2);
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM3);
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM4);
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_SPI2);
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA1);
    return;
}

/**
 * @brief Очистить все pending-флаги
 * @details Очищаются флаги: 
 *          - EXTI линий 0..3
 *          - TIM1 BRK аппаратная остановка
 *          - TIM2/3/4 обновление
 *          - DMA1 общий флаг прерывания на каналах 4 и 5
 */
static void clear_pending_flags (void) {
    LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_0);
    LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_1);
    LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_2);
    LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_3);
    LL_TIM_ClearFlag_BRK(TIM1);
    LL_TIM_ClearFlag_UPDATE(TIM2);
    LL_TIM_ClearFlag_UPDATE(TIM3);
    LL_TIM_ClearFlag_UPDATE(TIM4);
    LL_DMA_ClearFlag_GI4(DMA1);
    LL_DMA_ClearFlag_GI5(DMA1);
    return;
}

/**
 * @brief Отпущены ли кнопки
 * @retval true если все кнопки отпущены
 * @retval false если хотя бы одна кнопка нажата
 */
static inline bool is_buttons_released (void) {
    return (Pin_Get_State(&BUTTON_UP) && 
            Pin_Get_State(&BUTTON_REJECT) && 
            Pin_Get_State(&BUTTON_DOWN) && 
            Pin_Get_State(&BUTTON_ACCEPT));
}

/**
 * @brief Обработчик входа и выхода из сна
 * @details используется инструкция `__WFI()`, МК просыпается от любого прерывания
 *          поэтому используется `enter_critsec()`, чтобы выключить все прерывания
 * @note в функции реализована процедура ожидания момента, когда все кнопки будут опущены
 */
static void enter_stop_mode (void) {
    // гарантируем тактирование PWR
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);

    // запрещаем все прерывания и очищаем pending-флаги
    enter_critsec();
    clear_pending_flags();

    // после входа в low power mode использовать low power regulator
    LL_PWR_SetRegulModeDS(LL_PWR_REGU_DSMODE_LOW_POWER);

    // указание использовать low power mode для инструкций __WFI() и __WFE()
    LL_PWR_SetPowerMode(LL_PWR_MODE_STOP_LPREGU);

    __WFI();

    // возвращаем настройки до входа в low power mode
    LL_PWR_SetPowerMode(LL_PWR_MODE_STOP_MAINREGU);
    LL_PWR_SetRegulModeDS(LL_PWR_REGU_DSMODE_MAIN);

    // включаем тактирование порта A
    // чтобы считать состояния входов кнопок
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_GPIOA);

    uint32_t cur_CYCCNT = DWT->CYCCNT;
    while (!is_buttons_released() && ((uint32_t)(DWT->CYCCNT - cur_CYCCNT) < SystemCoreClock)) { }

    LL_TIM_SetCounter(TIM4, 0);
    LL_TIM_ClearFlag_UPDATE(TIM4);
    TIM4_Start();

    // обрабатываем пришедшие прерывания
    exit_critsec();
    return;
}

/* ------------------------------------------------------------------ */
/* Публичные функции                                                  */
/* ------------------------------------------------------------------ */

bool power_manager_init (void) {
    // Настраиваем EXTI для всех кнопок
    if (!exti_config_pin(&BUTTON_UP)) {
        return false;
    }
    if (!exti_config_pin(&BUTTON_REJECT)) {
        return false;
    }
    if (!exti_config_pin(&BUTTON_DOWN)) {
        return false;
    }
    if (!exti_config_pin(&BUTTON_ACCEPT)) {
        return false;
    }

    // Сбрасываем таймер активности и запускаем его
    power_manager_kick();
    return true;
}

void power_manager_kick (void) {
    TIM2_Stop();
    cnt_minutes = 0;
    TIM2_Start();
    return;
}

void power_manager_sleep_now (void) {
    // 1. Гасим дисплей
    lcd_display_off();

    // 2. Отключаем ненужную периферию
    disable_peripherals();

    // 3. Разрешаем пробуждение от EXTI (уже настроено в exti_config_pin)
    //    Дополнительно можно отключить тактирование неиспользуемых блоков.

    // 4. Входим в режим STOP с низким потреблением
    enter_stop_mode();

    // --- После пробуждения (по EXTI) ---
    // 5. Восстанавливаем тактирование (HSE + PLL)
    SystemClock_Config(); // из main.c

    // 6. Включаем периферию обратно
    enable_peripherals();

    // 7. Включаем дисплей
    lcd_display_on();

    // 8. Сбрасываем таймер активности
    power_manager_kick();
}

void power_manager_tick (void) {
    if (cnt_minutes == SLEEP_TIME_MIN) {
        power_manager_sleep_now();
    }
    return;
}

/** @} */