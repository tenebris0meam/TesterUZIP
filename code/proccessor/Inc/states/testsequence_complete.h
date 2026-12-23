/**
 * @file testsequence_complete.h
 * @brief Заголовочный файл функций состояния ::TestSequenceComplete
 */

#ifndef TESTSEQUENCE_COMPLETE_H_
#define TESTSEQUENCE_COMPLETE_H_

#include "proccessor.h"

/**
 * @addtogroup STATE_RESULT
 * @{
 */

/** 
 * @brief Вход в состояние ::TestSequenceComplete
 * @details Сообщает экрану об итогах, включает зуммер и обновление экрана
 */
void proccessor_testsequencecomplete_on_enter (void);

/** 
 * @brief Выход из состояния ::TestSequenceComplete
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции
 */
void proccessor_testsequencecomplete_on_exit (void);

/** 
 * @brief Рутина состояния ::TestSequenceComplete
 * @details Поднимает ::ReturnToIdle
 */
void proccessor_testsequencecomplete_proccess (void);

/**
 * @brief Разобрать очередное событие в состоянии ::TestSequenceComplete
 * @details ::ReturnToIdle и ::TestDeniedByUser ведут в ::Idle_Setting
 *          ::AlertActive - в ::HardwareFail.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_testsequencecomplete_handle_event (Event event);

/** @} */

#endif /* TESTSEQUENCE_COMPLETE_H_ */