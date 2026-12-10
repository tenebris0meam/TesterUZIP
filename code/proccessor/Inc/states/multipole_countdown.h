#ifndef MULTIPOLE_COUNTDOWN_H_
#define MULTIPOLE_COUNTDOWN_H_

#include "proccessor.h"

/**
 * @addtogroup STATE_MULTIPOLE
 * @{
 */
/** @brief Запустить неблокирующий отсчёт ::MULTI_POLE_TEST_COUNTDOWN_SECONDS. */
void proccessor_multipole_countdown_on_enter(void);
/** @brief Приостановить обновление экрана на время генерации. */
void proccessor_multipole_countdown_on_exit(void);
/** @brief По окончании отсчёта поднимает ::CountdownComplete и событие экрану. */
void proccessor_multipole_countdown_process(void);
/**
 * @brief ::CountdownComplete ведёт в Generation; ::AlertActive - в HardwareFail (повторный ALERT не считается подтверждением); ::TestDeniedByUser и ::ReturnToIdle размыкают коммутацию и ведут в Idle_Setting.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_multipole_countdown_handle_event(Event event);

/** @} */
#endif /* MULTIPOLE_COUNTDOWN_H_ */
