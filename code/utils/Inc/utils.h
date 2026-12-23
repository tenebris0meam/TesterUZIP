/**
 * @file utils.h
 * @brief Заголовочный файл утилит
 */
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
 * @param conv_time_enum код времени @ref INA239_ConvTime_t
 * @return uint32_t время, мкс
 */
uint32_t get_val_from_conv_time (INA239_ConvTime_t conv_time_enum);

/**
 * @brief Число усреднений INA239 по коду из ADC_CONFIG.
 * @param avg_enum код усреднения @ref INA239_Avg_t
 * @return uint32_t число отсчётов
 */
uint32_t get_val_from_avg (INA239_Avg_t avg_enum);

#include "mux.h"
#include "commutator.h"

/** 
 * @brief Преобразовать линию коммутатора в адрес мультиплексора
 * @param act Номер линии коммутатора @ref Commutator_ActiveLine
 * @return MUX_ActiveLine адрес линии мультиплексора
 */
MUX_ActiveLine convert_activeline_commutator2mux (Commutator_ActiveLine act);

/** 
 * @brief Преобразовать адрес мультиплексора в линию коммутатора 
 * @param act Адрес линии мультиплексора @ref MUX_ActiveLine
 * @return Commutator_ActiveLine номер линии коммутатора
 */
Commutator_ActiveLine convert_activeline_mux2commutator (MUX_ActiveLine act);

/**
 * @brief Целочисленный квадратный корень из двойного беззнакового слова (округление вниз).
 * @param n двойное беззнаковое слово
 * @return uint64_t целочисленный квадратный корень
 */
uint64_t uint64_sqrt (uint64_t n);

/** @} */

#endif /* UTILS_H */