#ifndef TESTPASSED_H_
#define TESTPASSED_H_

#include "proccessor.h"

/**
 * @defgroup STATE_RESULT Результат проверки
 * @brief TestPassed, TestFailed и TestSequenceComplete.
 * @ingroup PROC_STATES
 */

/**
 * @addtogroup STATE_RESULT
 * @{
 */

/** 
 * @brief Вход в состояние State::TestPassed
 * @details Засчитывает результат проверки, используя model_handle_test_result() 
 */
void proccessor_testpassed_on_enter (void);

/** 
 * @brief Выход из состояния State::TestPassed
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции
 */
void proccessor_testpassed_on_exit (void);

/** 
 * @brief Рутина состояния State::TestPassed
 * @details Поднимает Event::TestResultRecorded или, если проверок больше нет, Event::TestSequenceFinished. */
void proccessor_testpassed_proccess (void);

/**
 * @brief Разобрать очередное событие в состоянии State::TestPassed
 * @details Event::TestResultRecorded ведёт в State::Commutation
 *          Event::TestSequenceFinished - в State::TestSequenceComplete
 *          Event::AlertActive - в State::HardwareFail
 *          Event::TestDeniedByUser - в State::Idle_Setting.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_testpassed_handle_event (Event event);

/** @} */

#endif /* TESTPASSED_H_ */