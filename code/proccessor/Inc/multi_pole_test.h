/**
 * @file multi_pole_test.h
 * @brief Заголовочный файл функций для многополюсного теста
 */

#ifndef MULTI_POLE_TEST_H_
#define MULTI_POLE_TEST_H_

#include <stdbool.h>
#include <stdint.h>
#include "params.h"

/**
 * @addtogroup STATE_MULTIPOLE
 * @{
 */

/** Длительность паузы после ожидаемого ALERT, секунд. */
#define MULTI_POLE_TEST_COUNTDOWN_SECONDS (3U)

/** @brief Запустить неблокирующий countdown. */
void multi_pole_test_start_countdown(void);

/**
 * @brief Проверить countdown.
 * @retval true после истечения заданного времени.
 * @retval false если время ещё не истекло
 */
bool multi_pole_test_countdown_finished(void);

/** 
 * @brief Получить оставшееся количество секунд
 * @return uint8_t сколько секунд осталось до завершения обратного отсчёта
 */
uint8_t multi_pole_test_countdown_remaining(void);

/**
 * @brief Проверка на необходимость многополюсного теста
 * 
 * @param dev Указатель на структуру описания устройства @ref Params_Device_TypeDef
 * @retval true если устройство нужно проверять с помощью многополюсного теста
 * @retval false если устройство проверяется патч-кордом FTP, кабелем K1 или 
 *         если устройство проверяется одним тестом с помощью щупов Щ1-Щ2
 */
bool multi_pole_test_is_device_needs_multipole (const Params_Device_TypeDef *dev);

/** @} */

#endif /* MULTI_POLE_TEST_H_ */