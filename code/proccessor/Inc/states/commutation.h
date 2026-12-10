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
/** @brief Вход в Commutation для проверки прибора: включает обновление экрана, готовит линии (proccessor_setup_lines()) и замыкает коммутацию. Если проверку выполнить нельзя, засчитывает её проваленной без подачи напряжения; если проверок нет - поднимает ::TestSequenceFinished. */
void proccessor_commutation_on_enter_checkdevice (void);
/** @brief Вход в Commutation для ручных режимов (только TESTER_MODES): активный разъём - щупы, коммутация замыкается. */
void proccessor_commutation_on_enter_probe (void);
/** @brief Выход из Commutation: приостанавливает обновление экрана на время генерации. */
void proccessor_commutation_on_exit (void);
/** @brief Каждый проход поднимает ::CommutationComplete. */
void proccessor_commutation_proccess_default (void);
/**
 * @brief ::CommutationComplete ведёт в Generation (для щупов - в MultiPoleWaitAlert, для разрядника только на первом пуске), ::TestSequenceFinished - в TestSequenceComplete, ::ReturnToIdle и ::TestDeniedByUser размыкают коммутацию и ведут в Idle_Setting, ::AlertActive - в HardwareFail.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_commutation_handle_event_default (Event);

/** @} */
#endif /* COMMUTATION_H_ */