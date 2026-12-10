#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include "ina239.h"

/**
 * @defgroup UTILS Утилиты
 * @brief Вспомогательные средства без привязки к узлу схемы.
 * @see @ref utils
 */
/**
 * @defgroup UTILS_MATH Вспомогательные функции
 * @brief Преобразования кодов INA239 и линий, целочисленный корень.
 * @ingroup UTILS
 */
/**
 * @addtogroup UTILS_MATH
 * @{
 */
/**
 * @brief Время преобразования INA239 по коду из ADC_CONFIG.
 * @param conv_time_enum код времени
 * @return время, мкс
 */
uint32_t get_val_from_conv_time (INA239_ConvTime_t conv_time_enum);
/**
 * @brief Число усреднений INA239 по коду из ADC_CONFIG.
 * @param avg_enum код усреднения
 * @return число отсчётов
 */
uint32_t get_val_from_avg (INA239_Avg_t avg_enum);

#include "mux.h"
#include "commutator.h"

/** @brief Линия коммутатора (с единицы) в адрес мультиплексора (с нуля). */
MUX_ActiveLine convert_activeline_commutator2mux (Commutator_ActiveLine);
/** @brief Адрес мультиплексора (с нуля) в линию коммутатора (с единицы). */
Commutator_ActiveLine convert_activeline_mux2commutator (MUX_ActiveLine);

/**
 * @brief Целочисленный квадратный корень (округление вниз).
 * @param n число
 * @return корень
 */
uint64_t uint64_sqrt (uint64_t n);

/** @} */
#endif /* UTILS_H */