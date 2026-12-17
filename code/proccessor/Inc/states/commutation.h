#ifndef COMMUTATION_H_
#define COMMUTATION_H_

#include "proccessor.h"

/**
 * @defgroup STATE_COMMUTATION Commutation
 * @brief Подготовка и замыкание коммутации очередной проверки.
 * @ingroup PROC_STATES
 */

/**
 * @addtogroup STATE_COMMUTATION
 * @{
 */

/** 
 * @brief Вход в State::Commutation для проверки прибора
 * @details Включает обновление экрана, готовит линии (proccessor_setup_lines()) и замыкает коммутацию
 *          если проверок нет - поднимает Event::TestSequenceFinished. 
 * @note Если проверку выполнить нельзя, засчитывает её проваленной без подачи напряжения
 */
void proccessor_commutation_on_enter_checkdevice (void);

/** 
 * @brief Вход в State::Commutation для ручных режимов (только TESTER_MODES)
 * @details Активный разъём - щупы, коммутация замыкается
 */
void proccessor_commutation_on_enter_probe (void);

/** 
 * @brief Выход из State::Commutation
 * @note Приостанавливает обновление экрана на время генерации
 */
void proccessor_commutation_on_exit (void);

/**
 * @brief Рутина состояния State::Commutation
 * @note Каждый проход поднимает Event::CommutationComplete. */
void proccessor_commutation_proccess_default (void);

/**
 * @brief Разобрать новое событие в состоянии State::Commutation
 * @details Event::CommutationComplete ведёт в Generation (для щупов - в MultiPoleWaitAlert, для разрядника только на первом пуске); 
 *          Event::TestSequenceFinished - в TestSequenceComplete;
 *          Event::ReturnToIdle и Event::TestDeniedByUser размыкают коммутацию и ведут в Idle_Setting;
 *          Event::AlertActive - в HardwareFail.
 * @param event текущее состояние для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_commutation_handle_event_default (Event event);

/** @} */

#endif /* COMMUTATION_H_ */