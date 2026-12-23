/**
 * @file buzzer.h
 * @brief Модуль звукового сигнала
 */
#ifndef BUZZER_H_
#define BUZZER_H_

#include "gpio.h"

/**
 * @defgroup BUZZER Зуммер
 * @brief Звуковой сигнал.
 * @see @ref buzzer
 */

/**
 * @addtogroup BUZZER
 * @{
 */

/** @brief Описание зуммера. */
typedef struct {
    const Pin_TypeDef *const pin;  /**< Пин зуммера (открытый сток, звук при низком уровне) */
    const uint32_t beep_time_ms;  /**< Длительность одного сигнала, мс */
} Buzzer_TypeDef;

/** 
 * @brief Включить зуммер на время Buzzer_TypeDef::beep_time_ms
 * @details Если сигнал уже звучит или нет свободной задачи отсчёта времени, ничего не делает
 */
void buzzer_turn_on (void);

/** @brief Выключить зуммер и сбросить признак звучания. */
void buzzer_turn_off (void);

/** 
 * @brief Обработка зуммера в главном цикле
 * @details выключает по истечении времени, а при нажатии кнопки включает
 */
void buzzer_routine (void);

/**
 * @brief Звучит ли зуммер сейчас.
 * @retval true если зуммер звучит
 * @retval false если зуммер не звучит
 */
bool buzzer_is_beep_in_operation (void);

extern const Buzzer_TypeDef buzzer;  ///< Зуммер платы.

/** @} */

#endif /* BUZZER_H_ */