/**
 * @file calc.h
 * @brief Модуль вычислений
 */
#ifndef CALC_H
#define CALC_H

#include "params.h"
#include <stdbool.h>
#include <stdint.h>

/**
 * @defgroup CALC Вычисления и регулятор
 * @brief Регулятор напряжения и тока, развёртка уставки и классификация измерений.
 * @see @ref calc
 */

/**
 * @defgroup CALC_LIMITS Константы регулятора
 * @brief Пороги тока, допуск по напряжению и предел скважности.
 * @ingroup CALC
 */

/**
 * @defgroup CALC_INTEGRATOR Интегратор
 * @brief Уставка, рампа и скважность для TIM1.
 * @ingroup CALC
 */

/**
 * @defgroup CALC_SWEEP Развёртка и классификация
 * @brief Шаги уставки, режим стабилизации тока и вердикт по измерениям.
 * @ingroup CALC
 */

/**
 * @defgroup CALC_MEASUREMENT Измерения
 * @brief Снимок кадра INA239 и метрики напряжения и тока.
 * @ingroup CALC
 */

/**
 * @addtogroup CALC_LIMITS
 * @{
 */

#define CALC_CURRENT_NOMINAL_nA (1000000L)  ///< Номинальный ток стабилизации, нА (1 мА).
#define CALC_CURRENT_LOW_nA 900000L  ///< Нижняя граница годного тока, нА.
#define CALC_CURRENT_HIGH_nA 2000000L  ///< Верхняя граница годного тока и порог перегрузки, нА (2 мА).
#define CALC_TARGET_TOLERANCE_PERCENT 5UL  ///< Допуск выхода на уставку, процентов.
#define CALC_DUTY_MAX_PPM (970000L)  ///< Предел скважности, ppm (97 %).

/** @} */

/**
 * @addtogroup CALC_MEASUREMENT
 * @{
 */

extern volatile bool have_new_data;  ///< Признак нового кадра INA239: взводится обменом по DMA, сбрасывается главным циклом.


/** @brief Последнее измерение INA239. */
typedef struct {
    int32_t voltage_uV;  /**< Напряжение на входе INA239 (после делителя) за вычетом падения на шунте, мкВ */
    int32_t current_nA;  /**< Ток через шунт, нА */
} CalcMetrics_TypeDef;

/** @} */

/**
 * @addtogroup CALC_SWEEP
 * @{
 */

/** @brief Режим классификации измерений: развёртка для TVS/варистора или для разрядника. */
typedef enum {
    CalcTestMode_SweepTVS, /**< Режим TVS-диода или варистора */
    CalcTestMode_SweepGDT  /**< Режим разрядника */
} CalcTestMode;

/**
 * @brief Выбрать алгоритм классификации: развёртка для TVS/варистора или для разрядника.
 * @param mode режим проверки
 */
void calc_set_test_mode (CalcTestMode mode);

/**
 * @brief Задать окно напряжений текущей проверки; границы пересчитываются в мкВ на входе INA239.
 * @param tp окно напряжений; NULL обнуляет границы
 */
void calc_set_test_params (const Params_TestParam_TypeDef *tp);

/**
 * @brief Начать развёртку уставки: зарегистрировать сторожевой таймер шага и выставить уставку шага 0.
 * @return false, если параметры не заданы, нет свободного таймера или уставка недопустима
 */
bool calc_start_sweep (void);   /* регистрирует delay, ставит шаг 0 */

/** @brief Сбросить развёртку: снять сторожевой таймер, обнулить шаг и режим стабилизации тока. */
void calc_reset_sweep (void);   /* снимает delay, обнуляет шаг/CC */

/** @} */

/**
 * @addtogroup CALC_INTEGRATOR
 * @{
 */

/**
 * @brief Согласовать период опроса TIM3 с настройками АЦП INA239 (читает ADC_CONFIG). Уставку не трогает.
 * @return false, если регистр INA239 не прочитан
 */
bool calc_integrator_Init (void);

/**
 * @brief Задать уставку регулятора. При изменении пересчитывает допуск и сбрасывает признак выхода на уставку.
 * @param target_voltage_after_div_uV уставка на входе INA239 (после делителя), мкВ
 */
void calc_integrator_set_target_voltage (uint32_t target_voltage_after_div_uV);

/** @brief Запомнить текущее значение `DWT->CYCCNT` как момент предыдущего шага интегратора. */
void calc_integrator_set_start_time (void);

/**
 * @brief Текущая уставка регулятора.
 * @return уставка на входе INA239, мкВ
 */
uint32_t calc_integrator_get_target_voltage (void);

/**
 * @brief Текущая скважность для TIM1.
 * @return скважность в миллионных долях (ppm); в режиме стабилизации тока - значение его интегратора
 */
int32_t calc_integrator_get_integral_value (void);

/** @brief Обнулить интегратор, метрики и развёртку. */
void calc_integrator_reset (void);

/** @} */

/**
 * @addtogroup CALC_SWEEP
 * @{
 */

/** @brief Вынести решение по текущим измерениям: поднимает события Device* (::Event). */
void calc_control (void);

/** @brief Шаг регулятора по последним измерениям (по напряжению; в режиме стабилизации тока - по току). */
void calc_step (void);

/** @} */

/**
 * @addtogroup CALC_MEASUREMENT
 * @{
 */

/** @brief Обновить метрики из снимка кадра INA239; напряжение и ток берутся из одного измерения. */
void calc_measurement_update (void);

/**
 * @brief Последние метрики.
 * @return указатель на внутреннюю структуру (только чтение)
 */
const CalcMetrics_TypeDef *calc_get_current_metrics (void);

/** @} */

#endif /* CALC_H */