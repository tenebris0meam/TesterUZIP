/**
 * @file multipole_wait_alert.h
 * @brief Заголовочный файл функций состояния MultiPoleWaitAlert
 */
#ifndef MULTIPOLE_WAIT_ALERT_H_
#define MULTIPOLE_WAIT_ALERT_H_

#include "proccessor.h"

/**
 * @defgroup STATE_MULTIPOLE Многополюсная проверка щупами
 * @brief Ожидание замыкания щупов по ALERT и последующий отсчёт.
 * @ingroup PROC_STATES
 */

/**
 * @addtogroup STATE_MULTIPOLE
 * @{
 */
 
#define CCR_VAL_MULTIPOLE (21U)  ///< Скважность минимальной генерации при ожидании замыкания щупов.

/** 
 * @brief Вход в состояние ::MultiPoleWaitAlert
 * @details Включает обновление экрана и запускает минимальную генерацию (::CCR_VAL_MULTIPOLE, порог шунта 500 нА), 
 *          чтобы замыкание щупов вызвало ALERT. 
 */
void proccessor_multipole_wait_alert_on_enter(void);

/** 
 * @brief Выход из состояния ::MultiPoleWaitAlert
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции
 */
void proccessor_multipole_wait_alert_on_exit(void);

/** 
 * @brief Рутина состояния ::MultiPoleWaitAlert
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции
 */
void proccessor_multipole_wait_alert_process(void);

/**
 * @brief Разобрать очередное событие в состоянии ::MultiPoleWaitAlert
 * @details ::AlertActive здесь - ожидаемое подтверждение:
 *          останавливает ШИМ, переинициализирует INA239, заново готовит линии, 
 *          замыкает коммутацию и ведёт в ::MultiPoleCountdown (при ошибке - в ::HardwareFail); 
 *          ::TestDeniedByUser и ::ReturnToIdle ведут в ::Idle_Setting.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_multipole_wait_alert_handle_event (Event event);

/** @} */

#endif /* MULTIPOLE_WAIT_ALERT_H_ */