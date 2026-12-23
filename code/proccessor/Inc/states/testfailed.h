/**
 * @file testfailed.h
 * @brief Заголовочный файл функций состояния ::TestFailed
 */

#ifndef TESTFAILED_H_
#define TESTFAILED_H_

#include "proccessor.h"

/**
 * @addtogroup STATE_RESULT
 * @{
 */

/** 
 * @brief Вход в состояние ::TestFailed
 * @details Засчитывает результат проверки, используя model_handle_test_result()
 */
void proccessor_testfailed_on_enter (void);

/** 
 * @brief Выход из состояния ::TestFailed
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции 
 */
void proccessor_testfailed_on_exit (void);

/** 
 * @brief Рутина состояния ::TestFailed
 * @details Поднимает ::TestResultRecorded или, если проверок больше нет, ::TestSequenceFinished. 
 */
void proccessor_testfailed_proccess (void);

/**
 * @brief Разобрать очередное событие в состоянии ::TestFailed
 * @details ::TestResultRecorded ведёт в ::Commutation
 *          ::TestSequenceFinished - в ::TestSequenceComplete
 *          ::AlertActive - в ::HardwareFail
 *          ::TestDeniedByUser - в ::Idle_Setting.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_testfailed_handle_event (Event event);

/** @} */

#endif /* TESTFAILED_H_ */