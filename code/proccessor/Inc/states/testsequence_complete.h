#ifndef TESTSEQUENCE_COMPLETE_H_
#define TESTSEQUENCE_COMPLETE_H_

#include "proccessor.h"

/**
 * @addtogroup STATE_RESULT
 * @{
 */
/** @brief Сообщает экрану об итогах, включает зуммер и обновление экрана. */
void proccessor_testsequencecomplete_on_enter (void);
/** @brief Ничего не делает. */
void proccessor_testsequencecomplete_on_exit (void);
/** @brief Поднимает ::ReturnToIdle. */
void proccessor_testsequencecomplete_proccess (void);
/**
 * @brief ::ReturnToIdle и ::TestDeniedByUser ведут в Idle_Setting, ::AlertActive - в HardwareFail.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_testsequencecomplete_handle_event (Event);

/** @} */
#endif /* TESTSEQUENCE_COMPLETE_H_ */