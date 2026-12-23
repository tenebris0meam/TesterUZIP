/**
 * @file spi.h
 * @brief Контроллер разделяемой шины SPI2.
 *
 * @details На шине два ведомых: INA239 (измерение, обмен по DMA из
 *          прерывания TIM3), экран NT75451 (кадр из главного цикла).
 *
 *          ПРАВИЛА, на которых всё держится:
 *
 *          1. Дверь к шине одна. Кто бы ни обращался к SPI2 - через DMA или
 *             побайтно - он сначала берёт шину через SPIController_TypeDef::capture, а в конце
 *             отдаёт через SPIController_TypeDef::release. Второго пути нет.
 *          2. SPIController_TypeDef::capture атомарен относительно прерываний и НЕ отбирает шину
 *             у текущего владельца. Занято - значит занято.
 *          3. SPIController_TypeDef::capture сам настраивает шину под запрошенное устройство:
 *             режим CPOL/CPHA и направление обмена.
 *          4. Из прерывания шину не ждут. Занято - пропускаем такт и выходим.
 *             Ожидание SPIController_TypeDef::wait_done - только для главного цикла.
 *          5. Между транзакциями SPI2 остаётся ВКЛЮЧЁННЫМ и настроенным на
 *             INA239: синхронный обмен идёт без DMA и застаёт шину готовой.
 *          6. В обработчике прерывания НЕ ждут опустошения сдвигового
 *             регистра. Обработчик DMA только отмечает, что байты выложены,
 *             и взводит `signal`. Кто именно доводит обмен до конца - зависит
 *             от устройства, см. @ref SPI2_Release_Policy.
 */

#ifndef SPI_H
#define SPI_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @defgroup CORE_SPI Шина SPI2
 * @brief Арбитраж разделяемой шины SPI2 (INA239 и дисплей).
 * @ingroup CORE
 */

/**
 * @addtogroup CORE_SPI
 * @{
 */

/** @brief Размер буфера обмена, байт */
#define SPI_MAX_BUF_SIZE (256)

/** @brief Режим SPI: SPIxy, x - CPOL, y - CPHA. */
typedef enum {
    SPI00, ///< CPOL=0; CPHA=0
    SPI01, ///< CPOL=0; CPHA=1
    SPI10, ///< CPOL=1; CPHA=0
    SPI11 ///< CPOL=1; CPHA=1
} SPI_Modes;

/** @brief Направление обмена. */
typedef enum {
    SPI_FullDuplex, ///< Полный дуплекс: приём и передача
    SPI_HalfDuplex_RX, ///< Полудуплекс: приём
    SPI_HalfDuplex_TX ///< Полудуплекс: передача
} SPI_TransferDirection;

/** @brief Результат обращения к контроллеру шины. */
typedef enum {
    SPICtrlStatus_Allow, ///< Захват шины разрешён контроллером
    SPICtrlStatus_Deny, ///< Захват шины запрещён контроллером
    SPICtrlStatus_Timeout, ///< Превышено время ожидания освобождения шины
    SPICtrlStatus_Count ///< Служебное значение: количество статусов контроллера шины SPI
} SPIController_Status;

/** @brief Устройства на шине SPI2. */
typedef enum {
    INA239, ///< Монитор тока-напряжения-мощности
    LCD, ///< Дисплей
    SPIDevices_Count ///< Служебное значение: количество устройств на шине
} SPIDevices;

/**
 * @brief Кто доводит обмен до конца и отпускает шину.
 * @details Прерывание DMA приходит, когда байт ЗАПИСАН в регистр данных, а не
 *          когда он сдвинут наружу. Ждать опустошения сдвигового регистра в
 *          обработчике нельзя - он на это время блокирует систему.
 */
typedef enum {
    /**
     * Полный дуплекс: признак конца даёт ПРИЁМ. Последний принятый байт
     * означает, что кадр уже вытактован, ждать нечего - шину отпускает
     * сам обработчик DMA.
     */
    SPI2_ReleaseInIsr,

    /**
     * Полудуплекс на передачу: после прерывания DMA последний байт ещё в
     * сдвиговом регистре. Обработчик только отмечает завершение, а шину
     * доводит и отпускает владелец из главного цикла через SPIController_TypeDef::wait_done.
     */
    SPI2_ReleaseByOwner
} SPI2_Release_Policy;

/** @brief Интерфейс контроллера шины SPI2: таблица функций. */
typedef struct {
    /**
     * @brief Взять шину атомарно, не отбирая её у владельца.
     * @param requested_device устройство, под которое настраивается шина
     * @return SPIController_Status статус контроллера шины SPI
     * @retval ::SPICtrlStatus_Allow шина успешно захвачена
     * @retval ::SPICtrlStatus_Deny контроллер отклонил
     */
    SPIController_Status (*capture) (SPIDevices dev);

    /** @brief Отдать шину: снять CS, остановить DMA, вернуть режим по умолчанию. */
    void (*release) (void);

    /**
     * @brief Запустить обмен по DMA
     * @param data указатель на данные для передачи
     * @param datasize число байт для передачи
     * @param ans указатель на буфер для приёма ответа
     * @param anssize размер буфера для приёма ответа
     * @param timeout не используется
     * @return SPIController_Status статус выполнения операции
     * @retval ::SPICtrlStatus_Allow DMA-запрос успешно передан
     * @retval ::SPICtrlStatus_Deny 
     *         - указатель на данные для передачи нулевой или имеет нулевую длину
     *         - указатель на буфер приёма нулевой или имеет нулевую длину
     *         - инициализация каналов 4 или 5 DMA контроллера завершилась с ошибкой
     *         - запуск DMA-трансфера завершился с ошибкой
     * @note функция должна вызываться только владельцем шины
     */
    SPIController_Status (*operate) (const uint8_t *data, 
                                     const uint32_t datasize, 
                                     uint8_t *ans, 
                                     const uint32_t anssize, 
                                     const uint32_t timeout);

    /**
     * @brief Отметить, что DMA закончил перекладывать байты.
     * @details Зовут обработчики DMA1_Channel4/5. Взводит signal владельца и,
     *          если политика это позволяет, отпускает шину.
     */
    void (*complete) (void);

    /** @brief Взвести флаг, переданный владельцем. */
    void (*signalize) (void);

    /** 
     * @brief Отдать время последнего взведения флага
     * @return uint32_t значение регистра `DWT->CYCCNT` в момент последнего взведения флага
     */
    uint32_t (*get_last_signalize_time) (void);

    /** 
     * @brief Занята ли шина прямо сейчас
     * @retval true занята
     * @retval false свободна
     */
    bool (*is_busy) (void);

    /** 
     * @brief Передать пользовательский флаг контроллеру SPI
     * @param signal Указатель на пользовательский флаг
     */
    void (*set_signal) (volatile bool *signal);

    /**
     * @brief Дождаться конца обмена, довести его и отпустить шину.
     * @warning ТОЛЬКО из главного цикла: ожидание разбудит прерывание.
     * @param timeout_ms количество миллисекунд, которое можно ждать
     * @retval ::SPICtrlStatus_Allow обмен завершён, шина отпущена
     * @retval ::SPICtrlStatus_Timeout не дождались; шина отпущена принудительно
     */
    SPIController_Status (*wait_done) (uint32_t timeout_ms);
} SPIController_TypeDef;

/** @brief Единственная точка доступа к шине SPI2. */
extern const SPIController_TypeDef spi2ctrl;

/**
 * @brief Инициализировать SPI2 и линии CS. Режим по умолчанию - INA239 (SPI mode 1, полный дуплекс).
 * @return true, если шина включена
 */
bool SPI2_Init (void);

/** @} */

#endif /* SPI_H */