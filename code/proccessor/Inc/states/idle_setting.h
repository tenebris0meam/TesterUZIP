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

/** 
 * @brief Вход в состояние State::Idle_Setting
 * @details возвращает штатные пороги шунта INA239 и включает обновление экрана
 */
void proccessor_idle_on_enter (void);

/** 
 * @brief Выход из состояния State::Idle_Setting
 * @details Начало прогона: сбрасывает результаты и развёртку, 
 *          выбирает обработчики по типу компонента (@sa resolver), выделяет массив результатов
 *          при неудаче поднимает Event::ReturnToIdle. */
void proccessor_idle_on_exit (void);

/** 
 * @brief Рутина состояния State::Idle_Setting
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции
 */
void proccessor_idle_proccess (void);

/**
 * @brief Разобрать очередное событие в состоянии State::Idle_Setting
 * @details Event::TestConfirmedByUser ведёт в State::Commutation
 *          Event::ReturnToIdle - в State::Idle_Setting
 *          Event::AlertActive - в State::HardwareFail.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_idle_handle_event (Event event);

/** @} */

#endif /* IDLE_SETTING_H_ */