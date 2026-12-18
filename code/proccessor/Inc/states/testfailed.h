#ifndef TESTFAILED_H_
#define TESTFAILED_H_

#include "proccessor.h"

/**
 * @addtogroup STATE_RESULT
 * @{
 */

/** 
 * @brief Вход в состояние State::TestFailed
 * @details Засчитывает результат проверки, используя model_handle_test_result()
 */
void proccessor_testfailed_on_enter (void);

/** 
 * @brief Выход из состояния State::TestFailed
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции 
 */
void proccessor_testfailed_on_exit (void);

/** 
 * @brief Рутина состояния State::TestFailed
 * @details Поднимает Event::TestResultRecorded или, если проверок больше нет, Event::TestSequenceFinished. 
 */
void proccessor_testfailed_proccess (void);

/**
 * @brief Разобрать очередное событие в состоянии State::TestFailed
 * @details Event::TestResultRecorded ведёт в State::Commutation
 *          Event::TestSequenceFinished - в State::TestSequenceComplete
 *          Event::AlertActive - в State::HardwareFail
 *          Event::TestDeniedByUser - в State::Idle_Setting.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_testfailed_handle_event (Event event);

/** @} */

#endif /* TESTFAILED_H_ */