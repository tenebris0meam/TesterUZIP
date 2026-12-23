/**
 * @file testpassed.h
 * @brief Заголовочный файл функций состояния ::TestFailed
 */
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
 * @brief Вход в состояние ::TestPassed
 * @details Засчитывает результат проверки, используя model_handle_test_result() 
 */
void proccessor_testpassed_on_enter (void);

/** 
 * @brief Выход из состояния ::TestPassed
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции
 */
void proccessor_testpassed_on_exit (void);

/** 
 * @brief Рутина состояния ::TestPassed
 * @details Поднимает ::TestResultRecorded или, если проверок больше нет, ::TestSequenceFinished. */
void proccessor_testpassed_proccess (void);

/**
 * @brief Разобрать очередное событие в состоянии ::TestPassed
 * @details ::TestResultRecorded ведёт в ::Commutation
 *          ::TestSequenceFinished - в ::TestSequenceComplete
 *          ::AlertActive - в ::HardwareFail
 *          ::TestDeniedByUser - в ::Idle_Setting.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_testpassed_handle_event (Event event);

/** @} */

#endif /* TESTPASSED_H_ */