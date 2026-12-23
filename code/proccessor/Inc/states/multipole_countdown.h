/**
 * @file multipole_countdown.h
 * @brief Заголовочный файл функций состояния ::MultiPoleCountdown
 */

#ifndef MULTIPOLE_COUNTDOWN_H_
#define MULTIPOLE_COUNTDOWN_H_

#include "proccessor.h"

/**
 * @addtogroup STATE_MULTIPOLE
 * @{
 */

/** 
 * @brief Вход в состояние ::MultiPoleCountdown
 * @details Запустить неблокирующий отсчёт ::MULTI_POLE_TEST_COUNTDOWN_SECONDS с
 */
void proccessor_multipole_countdown_on_enter(void);

/** 
 * @brief Выход из состояния ::MultiPoleCountdown
 * @details Приостановить обновление экрана на время генерации
 */
void proccessor_multipole_countdown_on_exit(void);

/** 
 * @brief Рутина состояния ::MultiPoleCountdown
 * @details По окончании отсчёта поднимает ::CountdownComplete и событие экрану
 */
void proccessor_multipole_countdown_process(void);

/**
 * @brief Разобрать очередное событие в состоянии ::MultiPoleCountdown
 * @details ::CountdownComplete ведёт в ::Generation
 *          ::AlertActive - в ::HardwareFail (повторный ALERT не считается подтверждением)
 *          ::TestDeniedByUser и ::ReturnToIdle размыкают коммутацию и ведут в ::Idle_Setting.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_multipole_countdown_handle_event(Event event);

/** @} */

#endif /* MULTIPOLE_COUNTDOWN_H_ */
