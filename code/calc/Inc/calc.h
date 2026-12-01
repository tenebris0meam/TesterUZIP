#ifndef CALC_H
#define CALC_H

#include "params.h"
#include <stdbool.h>
#include <stdint.h>

#define CALC_CURRENT_NOMINAL_nA (1000000L)
#define CALC_CURRENT_LOW_nA 900000L
#define CALC_CURRENT_HIGH_nA 2000000L
#define CALC_TARGET_TOLERANCE_PERCENT 5UL
#define CALC_DUTY_MAX_PPM (970000L)

extern volatile bool have_new_data;


/** @brief Последнее измерение INA239. */
typedef struct {
    int32_t voltage_uV;  /**< Напряжение на входе INA239 (после делителя) за вычетом падения на шунте, мкВ */
    int32_t current_nA;  /**< Ток через шунт, нА */
} CalcMetrics_TypeDef;

typedef enum {
    CalcTestMode_SweepTVS,
    CalcTestMode_SweepGDT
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
/** @brief Запомнить текущее значение DWT->CYCCNT как момент предыдущего шага интегратора. */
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

/** @brief Вынести решение по текущим измерениям: поднимает события Device* (::Event). */
void calc_control (void);
/** @brief Шаг регулятора по последним измерениям (по напряжению; в режиме стабилизации тока - по току). */
void calc_step (void);
/** @brief Обновить метрики из снимка кадра INA239; напряжение и ток берутся из одного измерения. */
void calc_measurement_update (void);
/**
 * @brief Последние метрики.
 * @return указатель на внутреннюю структуру (только чтение)
 */
const CalcMetrics_TypeDef *calc_get_current_metrics (void);

#endif /* CALC_H */
