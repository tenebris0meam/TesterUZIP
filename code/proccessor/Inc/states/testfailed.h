#ifndef TESTFAILED_H_
#define TESTFAILED_H_

#include "proccessor.h"

/**
 * @addtogroup STATE_RESULT
 * @{
 */
/** @brief Засчитывает результат проверки (model_handle_test_result()). */
void proccessor_testfailed_on_enter (void);
/** @brief Ничего не делает. */
void proccessor_testfailed_on_exit (void);
/** @brief Поднимает ::TestResultRecorded или, если проверок больше нет, ::TestSequenceFinished. */
void proccessor_testfailed_proccess (void);
/**
 * @brief ::TestResultRecorded ведёт в Commutation, ::TestSequenceFinished - в TestSequenceComplete, ::AlertActive - в HardwareFail, ::TestDeniedByUser - в Idle_Setting.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_testfailed_handle_event (Event);

/** @} */
#endif /* TESTFAILED_H_ */