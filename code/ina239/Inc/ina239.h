/**
 ******************************************************************************
 * @file    ina239.h
 * @brief   Драйвер для INA239 (85-V, 16-Bit, High-Precision Power Monitor,
 *          SPI Interface) под STM32 HAL.
 *
 * Источник: Texas Instruments INA239 datasheet SLYS027A (Rev. A, May 2022)
 * https://static.chipdip.ru/lib/187/DOC055187018.pdf
 *
 * Драйвер предоставляет доступ к "сырым" регистрам устройства без
 * автоматического расчёта SHUNT_CAL / CURRENT_LSB. Преобразование сырых
 * кодов в физические величины (шунт, шина, температура) выполняется по
 * фиксированным LSB-константам из datasheet (Table 8-1).
 * Пересчёт CURRENT/POWER в физические единицы (Section 8.1.2) остаётся
 * на стороне пользователя, так как зависит от выбранного Rshunt/Imax.
 ******************************************************************************
 */

#ifndef INA239_H
#define INA239_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "stm32f103xb.h"

/**
 * @defgroup INA239 Монитор INA239
 * @brief Драйвер монитора тока и напряжения INA239 (SPI) и его настройка под тестер.
 * @see @ref ina239_module
 */
/**
 * @defgroup INA239_REGISTERS Регистры и идентификаторы
 * @brief Адреса регистров и ожидаемые значения ID.
 * @ingroup INA239
 */
/**
 * @defgroup INA239_BITFIELDS Поля регистров
 * @brief Позиции и маски полей CONFIG, ADC_CONFIG и DIAG_ALRT.
 * @ingroup INA239
 */
/**
 * @defgroup INA239_SCALE Масштаб и пороги
 * @brief LSB измерений, SHUNT_CAL и пороги защиты.
 * @ingroup INA239
 */
/**
 * @defgroup INA239_TYPES Типы драйвера
 * @brief Режимы, время преобразования, усреднение, код результата и хэндл.
 * @ingroup INA239
 */
/**
 * @defgroup INA239_DRIVER Функции драйвера
 * @brief Обмен по SPI и доступ к регистрам.
 * @ingroup INA239
 */
/**
 * @addtogroup INA239_SCALE
 * @{
 */
// #define SHUNT_MAX_CURRENT_nA (1500000) // nA
// #define SHUNT_CURRENT_LSB (46) // nA/LSB
// #define SHUNT_CONDUCTANCE_mS (45455) // mS (1 / kOhm)
// формула 819,2e6 * SHUNT_CURRENT_LSB * SHUNT_RESISTANCE_Ohm
#if defined DEBUG
#define SHUNT_CAL_RAW   0x0339L
#else 
#define SHUNT_CAL_RAW   0x0F5CUL  ///< CURRENT_LSB = 32 nA/LSB, SHUNT_CAL = 3932
#define SOVL_RAW        0x7D00L  ///< 150 mV limit, 160mV/5uV = 32000
#endif
#define BOVL_RAW        0x6720L  ///< 82.5V limit, 82.5V/3.125mV = 26400
#define SOVL_2mA        0x2260L  ///< 44 mV limit, 44mV/5uV = 8800
#define SOVL_500nA      0x0898L  ///< 11 mV limit, 11mV/5uV = 2200
#define SOVL_MAX        0x7FFFL  ///< 163.83 mV, 163.83 mV / 22 Ohm = 7.45 mA
#define SOVL_MIN        0x8000L  ///< -163.84 mV

#define VBUS_IMPEDANCE_Ohm 0x000F4240L ///< Входное сопротивление VBUS, Ом (1МОм)

/** @} */
/**
 * @addtogroup INA239_REGISTERS
 * @{
 */
/* =========================================================================
 *  Адреса регистров (datasheet Table 7-3)
 * ========================================================================= */
#define INA239_REG_CONFIG          0x00U  /**< Configuration,                16 бит, R/W */
#define INA239_REG_ADC_CONFIG      0x01U  /**< ADC Configuration,             16 бит, R/W */
#define INA239_REG_SHUNT_CAL       0x02U  /**< Shunt Calibration,             16 бит, R/W */
#define INA239_REG_VSHUNT          0x04U  /**< Shunt Voltage Measurement,     16 бит, R */
#define INA239_REG_VBUS            0x05U  /**< Bus Voltage Measurement,       16 бит, R */
#define INA239_REG_DIETEMP         0x06U  /**< Temperature Measurement,       16 бит, R */
#define INA239_REG_CURRENT         0x07U  /**< Current Result,                16 бит, R */
#define INA239_REG_POWER           0x08U  /**< Power Result,                  24 бит, R */
#define INA239_REG_DIAG_ALRT       0x0BU  /**< Diagnostic Flags and Alert,    16 бит, R/W */
#define INA239_REG_SOVL            0x0CU  /**< Shunt Overvoltage Threshold,   16 бит, R/W */
#define INA239_REG_SUVL            0x0DU  /**< Shunt Undervoltage Threshold,  16 бит, R/W */
#define INA239_REG_BOVL            0x0EU  /**< Bus Overvoltage Threshold,     16 бит, R/W */
#define INA239_REG_BUVL            0x0FU  /**< Bus Undervoltage Threshold,    16 бит, R/W */
#define INA239_REG_TEMP_LIMIT      0x10U  /**< Temperature Over-Limit,        16 бит, R/W */
#define INA239_REG_PWR_LIMIT       0x11U  /**< Power Over-Limit Threshold,    16 бит, R/W */
#define INA239_REG_MANUFACTURER_ID 0x3EU  /**< Manufacturer ID ("TI"),        16 бит, R */
#define INA239_REG_DEVICE_ID       0x3FU  /**< Device ID / Revision,          16 бит, R */

/* Ожидаемые значения ID (datasheet 7.6.1.16 / 7.6.1.17) */
#define INA239_MANUFACTURER_ID_VALUE 0x5449U  /**< ASCII "TI" */
#define INA239_DEVICE_ID_VALUE       0x2391U  /**< DIEID=0x239, REV_ID=0x1 */

/** @} */
/**
 * @addtogroup INA239_SCALE
 * @{
 */
/* =========================================================================
 *  LSB / масштабные коэффициенты (datasheet Table 8-1, Section 7.6.1.x)
 * ========================================================================= */
#define INA239_VSHUNT_LSB_RANGE0_uV  5U  /**< 5 uV/LSB   при ADCRANGE = 0 (±163.84 mV) */
#define INA239_VSHUNT_LSB_RANGE1_nV  1250U  /**< 1.25 uV/LSB при ADCRANGE = 1 (±40.96 mV) */
#define INA239_VBUS_LSB_uV           3125U  /**< 3.125 mV/LSB */
#define INA239_DIETEMP_LSB_MC        125U  /**< 125 m°C/LSB */
#if defined DEBUG
#define INA239_CURRENT_LSB_nA        46U  /**< 46 nA/LSB */
#else 
#define INA239_CURRENT_LSB_nA        32U  /**< 32 nA/LSB */
#endif

/** @} */
/**
 * @addtogroup INA239_BITFIELDS
 * @{
 */
/* =========================================================================
 *  CONFIG register (0x00) — битовые поля (datasheet 7.6.1.1)
 * ========================================================================= */
#define INA239_CONFIG_RST_Pos        15U  /**< Позиция поля RST в регистре CONFIG */
#define INA239_CONFIG_RST_Msk        (1U << INA239_CONFIG_RST_Pos)  /**< Маска поля RST в регистре CONFIG */
#define INA239_CONFIG_CONVDLY_Pos    6U  /**< Позиция поля CONVDLY в регистре CONFIG */
#define INA239_CONFIG_CONVDLY_Msk    (0xFFU << INA239_CONFIG_CONVDLY_Pos)  /**< шаг 2 мс, 0..510 мс */
#define INA239_CONFIG_ADCRANGE_Pos   4U  /**< Позиция поля ADCRANGE в регистре CONFIG */
#define INA239_CONFIG_ADCRANGE_Msk   (1U << INA239_CONFIG_ADCRANGE_Pos)  /**< Маска поля ADCRANGE в регистре CONFIG */

/** @} */
/**
 * @addtogroup INA239_TYPES
 * @{
 */
/** @brief Диапазон измерений падения напряжения на шунте */
typedef enum {
    INA239_ADCRANGE_163_84_MV = 0, /**< ±163.84 mV, 5 uV/LSB */
    INA239_ADCRANGE_40_96_MV  = 1  /**< ±40.96 mV,  1.25 uV/LSB */
} INA239_AdcRange_t;

/** @} */
/**
 * @addtogroup INA239_BITFIELDS
 * @{
 */
/* =========================================================================
 *  ADC_CONFIG register (0x01) — битовые поля (datasheet 7.6.1.2)
 * ========================================================================= */
#define INA239_ADCCFG_MODE_Pos       12U  /**< Позиция поля MODE в регистре ADC_CONFIG */
#define INA239_ADCCFG_MODE_Msk       (0xFU << INA239_ADCCFG_MODE_Pos)  /**< Маска поля MODE в регистре ADC_CONFIG */
#define INA239_ADCCFG_VBUSCT_Pos     9U  /**< Позиция поля VBUSCT в регистре ADC_CONFIG */
#define INA239_ADCCFG_VBUSCT_Msk     (0x7U << INA239_ADCCFG_VBUSCT_Pos)  /**< Маска поля VBUSCT в регистре ADC_CONFIG */
#define INA239_ADCCFG_VSHCT_Pos      6U  /**< Позиция поля VSHCT в регистре ADC_CONFIG */
#define INA239_ADCCFG_VSHCT_Msk      (0x7U << INA239_ADCCFG_VSHCT_Pos)  /**< Маска поля VSHCT в регистре ADC_CONFIG */
#define INA239_ADCCFG_VTCT_Pos       3U  /**< Позиция поля VTCT в регистре ADC_CONFIG */
#define INA239_ADCCFG_VTCT_Msk       (0x7U << INA239_ADCCFG_VTCT_Pos)  /**< Маска поля VTCT в регистре ADC_CONFIG */
#define INA239_ADCCFG_AVG_Pos        0U  /**< Позиция поля AVG в регистре ADC_CONFIG */
#define INA239_ADCCFG_AVG_Msk        (0x7U << INA239_ADCCFG_AVG_Pos)  /**< Маска поля AVG в регистре ADC_CONFIG */

/** @} */
/**
 * @addtogroup INA239_TYPES
 * @{
 */
/* MODE (bits 15-12) */
/** @brief Режим работы АЦП (ADC_CONFIG.MODE). */
typedef enum {
    INA239_MODE_SHUTDOWN                    = 0x0, /**< Выключено */
    INA239_MODE_TRIG_BUS                    = 0x1, /**< Оцифровка напряжения шины по триггеру */
    INA239_MODE_TRIG_SHUNT                  = 0x2, /**< Оцифровка напряжения шунта по триггеру */
    INA239_MODE_TRIG_SHUNT_BUS              = 0x3, /**< Оцифровка напряжений шины и шунта по триггеру */
    INA239_MODE_TRIG_TEMP                   = 0x4, /**< Оцифровка температуры по триггеру */
    INA239_MODE_TRIG_TEMP_BUS               = 0x5, /**< Оцифровка температуры и напряжения шины по триггеру */
    INA239_MODE_TRIG_TEMP_SHUNT             = 0x6, /**< Оцифровка температуры и напряжения шунта по триггеру */
    INA239_MODE_TRIG_BUS_SHUNT_TEMP         = 0x7, /**< Оцифровка температуры, напряжения шунта и шины по триггеру */
    INA239_MODE_SHUTDOWN2                   = 0x8, /**< Выключено */
    INA239_MODE_CONT_BUS                    = 0x9, /**< Оцифровка напряжения шины в цикле */
    INA239_MODE_CONT_SHUNT                  = 0xA, /**< Оцифровка напряжения шунта в цикле */
    INA239_MODE_CONT_SHUNT_BUS              = 0xB, /**< Оцифровка напряжения шунта и шины в цикле */
    INA239_MODE_CONT_TEMP                   = 0xC, /**< Оцифровка температуры в цикле */
    INA239_MODE_CONT_BUS_TEMP               = 0xD, /**< Оцфировка температуры и напряжения шины в цикле */
    INA239_MODE_CONT_TEMP_SHUNT             = 0xE, /**< Оцифровка температуры и напряжения шунта в цикле */
    INA239_MODE_CONT_BUS_SHUNT_TEMP         = 0xF  /**< Оцифровка температуры, напряжения шунта и шины в цикле. Значение по-умолчанию после сброса */
} INA239_Mode_t;

/* Время преобразования (общий enum для VBUSCT/VSHCT/VTCT, datasheet 7.6.1.2) */
/** @brief Время преобразования канала (ADC_CONFIG.VBUSCT/VSHCT/VTCT). */
typedef enum {
    INA239_CT_50US   = 0x0, /**< Время преобразования канала = 50 мкс */
    INA239_CT_84US   = 0x1, /**< Время преобразования канала = 84 мкс */
    INA239_CT_150US  = 0x2, /**< Время преобразования канала = 150 мкс */
    INA239_CT_280US  = 0x3, /**< Время преобразования канала = 280 мкс */
    INA239_CT_540US  = 0x4, /**< Время преобразования канала = 540 мкс */
    INA239_CT_1052US = 0x5, /**< Время преобразования канала = 1,052 мс. Значение по-умолчанию после сброса */
    INA239_CT_2074US = 0x6, /**< Время преобразования канала = 2,074 мс */
    INA239_CT_4120US = 0x7  /**< Время преобразования канала = 4,12 мс */
} INA239_ConvTime_t;

/* Усреднение (AVG, biты 2-0) */
/** @brief Число усреднений (ADC_CONFIG.AVG). */
typedef enum {
    INA239_AVG_1    = 0x0, /**< Усреднения нет. Значение по-умолчанию после сброса */
    INA239_AVG_4    = 0x1, /**< Усреднение по 4-м выборкам */
    INA239_AVG_16   = 0x2, /**< Усреднение по 16-ти выборкам */
    INA239_AVG_64   = 0x3, /**< Усреднение по 64-м выборкам */
    INA239_AVG_128  = 0x4, /**< Усреднение по 128-ми выборкам */
    INA239_AVG_256  = 0x5, /**< Усреднение по 256-ти выборкам */
    INA239_AVG_512  = 0x6, /**< Усреднение по 512-ти выборкам */
    INA239_AVG_1024 = 0x7  /**< Усреднение по 1024-м выборкам */
} INA239_Avg_t;

/** @} */
/**
 * @addtogroup INA239_BITFIELDS
 * @{
 */
/* =========================================================================
 *  DIAG_ALRT register (0x0B) — битовые поля (datasheet 7.6.1.9)
 * ========================================================================= */
#define INA239_DIAG_ALATCH_Pos     15U  /**< Позиция поля ALATCH в регистре DIAG_ALRT */
#define INA239_DIAG_ALATCH_Msk     (1U << INA239_DIAG_ALATCH_Pos)  /**< Маска поля ALATCH в регистре DIAG_ALRT */
#define INA239_DIAG_CNVR_Pos       14U  /**< Позиция поля CNVR в регистре DIAG_ALRT */
#define INA239_DIAG_CNVR_Msk       (1U << INA239_DIAG_CNVR_Pos)  /**< Маска поля CNVR в регистре DIAG_ALRT */
#define INA239_DIAG_SLOWALERT_Pos  13U  /**< Позиция поля SLOWALERT в регистре DIAG_ALRT */
#define INA239_DIAG_SLOWALERT_Msk  (1U << INA239_DIAG_SLOWALERT_Pos)  /**< Маска поля SLOWALERT в регистре DIAG_ALRT */
#define INA239_DIAG_APOL_Pos       12U  /**< Позиция поля APOL в регистре DIAG_ALRT */
#define INA239_DIAG_APOL_Msk       (1U << INA239_DIAG_APOL_Pos)  /**< Маска поля APOL в регистре DIAG_ALRT */
#define INA239_DIAG_MATHOF_Pos     9U  /**< Позиция поля MATHOF в регистре DIAG_ALRT */
#define INA239_DIAG_MATHOF_Msk     (1U << INA239_DIAG_MATHOF_Pos)  /**< Маска поля MATHOF в регистре DIAG_ALRT */
#define INA239_DIAG_TMPOL_Pos      7U  /**< Позиция поля TMPOL в регистре DIAG_ALRT */
#define INA239_DIAG_TMPOL_Msk      (1U << INA239_DIAG_TMPOL_Pos)  /**< Маска поля TMPOL в регистре DIAG_ALRT */
#define INA239_DIAG_SHNTOL_Pos     6U  /**< Позиция поля SHNTOL в регистре DIAG_ALRT */
#define INA239_DIAG_SHNTOL_Msk     (1U << INA239_DIAG_SHNTOL_Pos)  /**< Маска поля SHNTOL в регистре DIAG_ALRT */
#define INA239_DIAG_SHNTUL_Pos     5U  /**< Позиция поля SHNTUL в регистре DIAG_ALRT */
#define INA239_DIAG_SHNTUL_Msk     (1U << INA239_DIAG_SHNTUL_Pos)  /**< Маска поля SHNTUL в регистре DIAG_ALRT */
#define INA239_DIAG_BUSOL_Pos      4U  /**< Позиция поля BUSOL в регистре DIAG_ALRT */
#define INA239_DIAG_BUSOL_Msk      (1U << INA239_DIAG_BUSOL_Pos)  /**< Маска поля BUSOL в регистре DIAG_ALRT */
#define INA239_DIAG_BUSUL_Pos      3U  /**< Позиция поля BUSUL в регистре DIAG_ALRT */
#define INA239_DIAG_BUSUL_Msk      (1U << INA239_DIAG_BUSUL_Pos)  /**< Маска поля BUSUL в регистре DIAG_ALRT */
#define INA239_DIAG_POL_Pos        2U  /**< Позиция поля POL в регистре DIAG_ALRT */
#define INA239_DIAG_POL_Msk        (1U << INA239_DIAG_POL_Pos)  /**< Маска поля POL в регистре DIAG_ALRT */
#define INA239_DIAG_CNVRF_Pos      1U  /**< Позиция поля CNVRF в регистре DIAG_ALRT */
#define INA239_DIAG_CNVRF_Msk      (1U << INA239_DIAG_CNVRF_Pos)  /**< Маска поля CNVRF в регистре DIAG_ALRT */
#define INA239_DIAG_MEMSTAT_Pos    0U  /**< Позиция поля MEMSTAT в регистре DIAG_ALRT */
#define INA239_DIAG_MEMSTAT_Msk    (1U << INA239_DIAG_MEMSTAT_Pos)  /**< Маска поля MEMSTAT в регистре DIAG_ALRT */

/** @} */
/**
 * @addtogroup INA239_TYPES
 * @{
 */
/* =========================================================================
 *  Коды результата операций драйвера
 * ========================================================================= */
/** @brief Код результата операции драйвера. */
typedef enum {
    INA239_OK           = 0, /**< Ошибок нет */
    INA239_ERROR_SPI    = 1, /**< Ошибка транзакции SPI (HAL_ERROR/HAL_TIMEOUT) */
    INA239_ERROR_BAD_ID = 2, /**< MANUFACTURER_ID / DEVICE_ID не совпал с ожидаемым */
    INA239_ERROR_PARAM  = 3  /**< Неверный аргумент (напр. NULL-указатель) */
} INA239_Status_t;

/* =========================================================================
 *  Хэндл устройства
 * ========================================================================= */
/** @brief Хэндл устройства INA239: шина, линия CS и таймаут. */
typedef struct {
    SPI_TypeDef  *hspi;    /**< указатель на SPI-интерфейс HAL */
    GPIO_TypeDef *cs_port; /**< порт GPIO для линии CS (программный CS) */
    uint32_t     cs_pin;   /**< пин GPIO для линии CS */
    uint32_t     timeout;  /**< таймаут SPI-транзакций, мс (например, 100) */
} INA239_Handle_t;

/** @} */
/**
 * @addtogroup INA239_DRIVER
 * @{
 */
/* =========================================================================
 *  Инициализация / базовые операции
 * ========================================================================= */

/**
 * @brief Инициализация хэндла драйвера INA239.
 * @param hdev указатель на структуру хэндла (заполняется данной функцией)
 * @param hspi указатель на инициализированный SPI 
 *             (SPI_Modes::SPI01 , SPI_TransferDirection::SPI_FullDuplex , см. примечание в ina239.c)
 * @param cs_port GPIO порт линии CS
 * @param cs_pin GPIO пин линии CS
 * @param timeout_ms таймаут SPI операций в мс
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK при успехе
 * @retval INA239_Status_t::INA239_ERROR_PARAM если 
 *         - @c hdev или
 *         - @c hspi или
 *         - @c cs_port
 *         равны NULL
 */
INA239_Status_t INA239_Init(INA239_Handle_t *hdev,
                            SPI_TypeDef *hspi,
                            GPIO_TypeDef *cs_port,
                            uint32_t cs_pin,
                            uint32_t timeout_ms);

/**
 * @brief  Проверка присутствия устройства на шине по MANUFACTURER_ID/DEVICE_ID.
 * @param hdev Указатель на хендл INA239
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK прочитанный идентификатор совпал с ожидаемым
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 * @retval INA239_Status_t::INA239_ERROR_BAD_ID если прочитанный идентификатор не совпал с ожидаемым
 */
INA239_Status_t INA239_CheckDeviceId(INA239_Handle_t *hdev);

/**
 * @brief  Программный сброс устройства (эквивалент POR).
 * @details Устанавливает CONFIG.RST = 1. Регистры возвращаются к значениям
 *          по умолчанию (datasheet 7.4.2). Бит самоочищается.
 * @param hdev Указатель на хендл INA239
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK программный сброс успешно выполнен
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_Reset(INA239_Handle_t *hdev);

/* =========================================================================
 *  Низкоуровневый доступ к регистрам (сырые данные)
 * ========================================================================= */

/**
 * @brief Чтение 16-битного регистра INA239 по SPI
 * @param hdev Указатель на хендл INA239
 * @param reg_addr адрес регистра (6 бит, INA239_REG_*)
 * @param[out] value указатель, куда будет записано прочитанное значение
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK значение успешно прочитано
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c value равны NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadRegister16(INA239_Handle_t *hdev, uint8_t reg_addr, uint16_t *value);

/**
 * @brief Запись в 16-битного регистра.
 * @param hdev Указатель на хендл INA239
 * @param reg_addr адрес регистра (6 бит, INA239_REG_*)
 * @param value значение для записи
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK значение успешно записано
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WriteRegister16(INA239_Handle_t *hdev, uint8_t reg_addr, uint16_t value);

/**
 * @brief Чтение 24-битного регистра (используется только для POWER, 0x08).
 * @param hdev Указатель на хендл INA239
 * @param reg_addr адрес регистра
 * @param[out] value указатель на 32-битную переменную; итоговое значение занимает
 *                   младшие 24 бита (старшие 8 бит равны 0).
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK 24х-битное значение успешно прочитано
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c value равны NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadRegister24(INA239_Handle_t *hdev, uint8_t reg_addr, uint32_t *value);

/* =========================================================================
 *  Регистр-специфичные обёртки (по-прежнему "сырые" коды, без пересчёта
 *  в физические единицы, кроме простого умножения на фиксированный LSB)
 * ========================================================================= */

/** 
 * @brief Запись CONFIG (0x00) целиком
 * @param hdev Указатель на хендл INA239
 * @param config_value Значение регистра CONFIG для записи
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр CONFIG успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WriteConfig(INA239_Handle_t *hdev, uint16_t config_value);

/** 
 * @brief Чтение регистра CONFIG (0x00)
 * @param hdev Указатель на хендл INA239
 * @param[out] config_value Указатель на переменную для сохранения значения регистра CONFIG
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра CONFIG успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c config_value равны NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadConfig(INA239_Handle_t *hdev, uint16_t *config_value);

/** 
 * @brief Запись ADC_CONFIG (0x01) целиком
 * @param hdev Указатель на хендл INA239
 * @param adc_config_value Значение регистра ADC_CONFIG для записи
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр ADC_CONFIG успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WriteAdcConfig(INA239_Handle_t *hdev, uint16_t adc_config_value);

/** 
 * @brief Чтение ADC_CONFIG (0x01) целиком
 * @param hdev Указатель на хендл INA239
 * @param[out] adc_config_value Указатель на переменную для сохранения значения регистра ADC_CONFIG
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра ADC_CONFIG успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c adc_config_value равны NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadAdcConfig(INA239_Handle_t *hdev, uint16_t *adc_config_value);

/**
 * @brief Сборка значения ADC_CONFIG (0x01) из отдельных полей и запись в регистр.
 * @note Пересчёт SHUNT_CAL не выполняется — пользователь при необходимости
 *       пишет SHUNT_CAL отдельно через INA239_WriteShuntCal().
 * @param hdev Указатель на хендл INA239
 * @param mode Режим оцифровки @ref INA239_Mode_t
 * @param vbus_ct Время оцифровки канала напряжения шины @ref INA239_ConvTime_t
 * @param vshunt_ct Время оцифровки канала напряжения шунта @ref INA239_ConvTime_t
 * @param avg Количество выборок для усреднения @ref INA239_Avg_t
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK конфигурация АЦП INA239 успешно завершена
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ConfigureAdc(INA239_Handle_t *hdev,
                                    INA239_Mode_t mode,
                                    INA239_ConvTime_t vbus_ct,
                                    INA239_ConvTime_t vshunt_ct,
                                    INA239_Avg_t avg);

/** 
 * @brief Установка диапазона шунта (CONFIG.ADCRANGE), остальные поля CONFIG сохраняются
 * @param hdev Указатель на хендл INA239
 * @param range Значение диапазона шунта @ref INA239_AdcRange_t
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK указанный диапазон успешно применён
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_SetAdcRange(INA239_Handle_t *hdev, INA239_AdcRange_t range);

/** 
 * @brief Чтение оцифрованного падения напряжения на шунте VSHNT (0x04)
 * @param hdev Указатель на хендл INA239
 * @param[out] raw Указатель на переменную для сохранения значения регистра VSHNT
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра VSHNT успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c raw равны NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadShuntVoltageRaw(INA239_Handle_t *hdev, int16_t *raw);

/**
 * @brief Чтение VSHUNT и пересчёт в микровольты по фиксированному LSB
 * @note 5 uV или 1.25 uV в зависимости от текущего ADCRANGE, который
 *       нужно передать явно — драйвер его не кэширует
 * @param hdev Указатель на хендл INA239
 * @param range Текущий диапазон измерений канала шунта @ref INA239_AdcRange_t
 * @param[out] shunt_uV Актуальное значение падения напряжения в микровольтах
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра VSHNT и преобразование в микровольты успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c shunt_uV равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadShuntVoltage_uV(INA239_Handle_t *hdev,
                                           INA239_AdcRange_t range,
                                           float *shunt_uV);

/** 
 * @brief Чтение оцифрованного значения напряжения шины VBUS (0x05)
 * @param hdev Указатель на хендл INA239
 * @param[out] raw Указатель на переменную для сохранения значения регистра VBUS
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра VBUS успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c raw равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadBusVoltageRaw(INA239_Handle_t *hdev, int16_t *raw);

/** 
 * @brief Чтение VBUS и пересчёт в милливольты (LSB = 3.125 mV)
 * @param hdev Указатель на хендл INA239
 * @param[out] bus_mV Актуальное значение напряжения шины в милливольтах
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра VBUS и преобразование в милливольты успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c bus_mV равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadBusVoltage_mV(INA239_Handle_t *hdev, float *bus_mV);

/** 
 * @brief Чтение сырого кода DIETEMP (0x06)
 * @note Значимые биты 15-4, младшие 4 бита зарезервированы
 * @param hdev Указатель на хендл INA239
 * @param[out] raw Указатель на переменную для сохранения значения регистра DIETEMP
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра DIETEMP успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c raw равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadTemperatureRaw(INA239_Handle_t *hdev, int16_t *raw);

/**
 * @brief Чтение температуры и пересчёт в миллиградусы Цельсия (LSB = 125 m°C).
 * @note Регистр хранит значение в битах 15-4, поэтому сырой код сдвигается
 *       вправо на 4 перед умножением на LSB.
 * @param hdev Указатель на хендл INA239
 * @param[out] temp_mC Актуальное значение температуры в миллиградусах Цельсия
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра DIETEMP и преобразование в милливольты успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c temp_mC равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadTemperature_mC(INA239_Handle_t *hdev, int32_t *temp_mC);

/** 
 * @brief Чтение сырого кода CURRENT (0x07)
 * @note Пересчёт в А — на стороне пользователя (нужен CURRENT_LSB)
 * @param hdev Указатель на хендл INA239
 * @param[out] raw Указатель на переменную для сохранения значения регистра CURRENT
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра CURRENT успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c raw равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadCurrentRaw(INA239_Handle_t *hdev, int16_t *raw);

/** 
 * @brief Чтение сырого кода POWER (0x08), 24 бита, unsigned
 * @note Пересчёт в Вт — на стороне пользователя
 * @param hdev Указатель на хендл INA239
 * @param[out] raw Указатель на переменную для сохранения значения регистра POWER
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра POWER успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c raw равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadPowerRaw(INA239_Handle_t *hdev, uint32_t *raw);

/** 
 * @brief Чтение SHUNT_CAL (0x02) в сыром виде (без вычисления по Rshunt/Imax)
 * @param hdev Указатель на хендл INA239
 * @param[out] shunt_cal Указатель на переменную для сохранения значения регистра SHUNT_CAL
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра SHUNT_CAL успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c shunt_cal равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_ReadShuntCal(INA239_Handle_t *hdev, uint16_t *shunt_cal);

/** 
 * @brief Записать SHUNT_CAL (0x02)
 * @note Бит 15 зарезервирован и маскируется
 * @param hdev Указатель на хендл INA239
 * @param shunt_cal Значение для записи в регистр SHUNT_CAL
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр SHUNT_CAL успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WriteShuntCal(INA239_Handle_t *hdev, uint16_t shunt_cal);

/**
 * @brief Чтение регистра диагностики/алертов DIAG_ALRT (0x0B)
 * @note Чтение сбрасывает защёлкнутые флаги (если ALATCH=1).
 * @param hdev Указатель на хендл INA239
 * @param[out] diag_alrt Указатель на переменную для сохранения значения регистра DIAG_ALRT
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK чтение регистра DIAG_ALRT успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c diag_alrt равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 * @ingroup FAULT_HANDLING
 */
INA239_Status_t INA239_ReadDiagAlert(INA239_Handle_t *hdev, uint16_t *diag_alrt);

/**
 * @brief Запись конфигурационных битов DIAG_ALRT (ALATCH, CNVR, SLOWALERT, APOL).
 * @param hdev Указатель на хендл INA239
 * @param diag_alrt Значение для записи в регистр DIAG_ALRT
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр DIAG_ALRT успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 * @ingroup FAULT_HANDLING
 */
INA239_Status_t INA239_WriteDiagAlert(INA239_Handle_t *hdev, uint16_t diag_alrt);

/** 
 * @brief Записать порог SOVL (0x0C) (верхний порог напряжения на шунте), сырой код
 * @param hdev Указатель на хендл INA239
 * @param sovl_raw Значение для записи в регистр SOVL
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр SOVL успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WriteShuntOvervoltageLimit(INA239_Handle_t *hdev, int16_t sovl_raw);

/** 
 * @brief Записать порог SUVL (0x0D) (нижний порог напряжения на шунте), сырой код
 * @param hdev Указатель на хендл INA239
 * @param suvl_raw Значение для записи в регистр SUVL
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр SUVL успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WriteShuntUndervoltageLimit(INA239_Handle_t *hdev, int16_t suvl_raw);

/** 
 * @brief Записать порог BOVL (0x0E) (верхний порог напряжения шины), сырой код
 * @param hdev Указатель на хендл INA239
 * @param bovl_raw Значение для записи в регистр BOVL
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр BOVL успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WriteBusOvervoltageLimit(INA239_Handle_t *hdev, uint16_t bovl_raw);

/** 
 * @brief Записать порог BUVL (0x0F) (нижний порог напряжения шины), сырой код
 * @param hdev Указатель на хендл INA239
 * @param buvl_raw Значение для записи в регистр BUVL
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр BUVL успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WriteBusUndervoltageLimit(INA239_Handle_t *hdev, uint16_t buvl_raw);

/** 
 * @brief Записать порог температуры TEMP_LIMIT (0x10)
 * @param hdev Указатель на хендл INA239
 * @param temp_limit_raw Значение для записи в регистр TEMP_LIMIT
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр TEMP_LIMIT успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WriteTempLimit(INA239_Handle_t *hdev, int16_t temp_limit_raw);

/** 
 * @brief Записать порог мощности PWR_LIMIT (0x11)
 * @param hdev Указатель на хендл INA239
 * @param pwr_limit_raw Значение для записи в регистр PWR_LIMIT
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр PWR_LIMIT успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 */
INA239_Status_t INA239_WritePowerLimit(INA239_Handle_t *hdev, uint16_t pwr_limit_raw);

/** 
 * @brief Чтение MANUFACTURER_ID (0x3E)
 * @param hdev Указатель на хендл INA239
 * @param[out] manuf_id Указатель на переменную для сохранения значения MANUFACTURER_ID
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр MANUFACTURER_ID успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c manuf_id равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 * @note ожидается 0x5449 ("TI")
 */
INA239_Status_t INA239_ReadManufacturerId(INA239_Handle_t *hdev, uint16_t *manuf_id);

/** 
 * @brief Чтение DEVICE_ID (0x3F)
 * @param hdev Указатель на хендл INA239
 * @param[out] device_id Указатель на переменную для сохранения значения DEVICE_ID
 * @return INA239_Status_t статус выполнения операции
 * @retval INA239_Status_t::INA239_OK запись в регистр DEVICE_ID успешно
 * @retval INA239_Status_t::INA239_ERROR_PARAM если @c hdev или @c device_id равен NULL
 * @retval INA239_Status_t::INA239_ERROR_SPI если контроллер SPI запретил захват шины или возникла ошибка SPI
 * @note ожидается 0x2391
 */
INA239_Status_t INA239_ReadDeviceId(INA239_Handle_t *hdev, uint16_t *device_id);

/** @} */

#ifdef __cplusplus
}
#endif

#endif /* INA239_H */
