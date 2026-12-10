#ifndef IDLE_SETTING_H_
#define IDLE_SETTING_H_

#include "proccessor.h"

/**
 * @defgroup STATE_IDLE Idle_Setting
 * @brief Ожидание команды оператора.
 * @ingroup PROC_STATES
 */
/**
 * @addtogroup STATE_IDLE
 * @{
 */
/** @brief Вход в Idle_Setting: возвращает штатные пороги шунта INA239 (после ручной генерации) и включает обновление экрана. */
void proccessor_idle_on_enter (void);
/** @brief Начало прогона: сбрасывает результаты и развёртку, выбирает обработчики по типу компонента (resolver_*), выделяет массив результатов; при неудаче поднимает ::ReturnToIdle. */
void proccessor_idle_on_exit (void);
/** @brief Ничего не делает. */
void proccessor_idle_proccess (void);
/**
 * @brief ::TestConfirmedByUser ведёт в Commutation, ::ReturnToIdle - в Idle_Setting, ::AlertActive - в HardwareFail.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_idle_handle_event (Event);

/** @} */
#endif /* IDLE_SETTING_H_ */