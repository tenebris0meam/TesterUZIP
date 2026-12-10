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
/** @brief Засчитывает результат проверки (model_handle_test_result()). */
void proccessor_testpassed_on_enter (void);
/** @brief Ничего не делает. */
void proccessor_testpassed_on_exit (void);
/** @brief Поднимает ::TestResultRecorded или, если проверок больше нет, ::TestSequenceFinished. */
void proccessor_testpassed_proccess (void);
/**
 * @brief ::TestResultRecorded ведёт в Commutation, ::TestSequenceFinished - в TestSequenceComplete, ::AlertActive - в HardwareFail, ::TestDeniedByUser - в Idle_Setting.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_testpassed_handle_event (Event);

/** @} */
#endif /* TESTPASSED_H_ */