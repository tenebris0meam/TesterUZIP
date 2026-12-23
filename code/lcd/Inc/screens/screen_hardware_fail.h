/**
 * @file screen_hardware_fail.h
 * @brief Заголовочный файл функций экрана ::ScreenHardwareFail
 */
 
#ifndef SCREEN_HARDWARE_FAIL_H_
#define SCREEN_HARDWARE_FAIL_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_SYSTEM
 * @{
 */

/** @brief Запомнить причины аварии для показа. */
void screen_hardwarefail_on_enter (void);

/**
 * @brief Вызывается при уходе с экрана ::ScreenHardwareFail.
 * @ingroup FAULT_HANDLING
 */
void screen_hardwarefail_on_exit (void);

/**
 * @brief Рисует экран ::ScreenHardwareFail; вызывается для каждой полосы кадра.
 * @ingroup FAULT_HANDLING
 */
void screen_hardwarefail_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenHardwareFail. 
 * @details Enter подтверждает очередную причину; когда подтверждены все, поднимается ::EnterAccepted и открывается главный экран.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 * @ingroup FAULT_HANDLING
 */
ScreenID screen_hardwarefail_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_HARDWARE_FAIL_H_ */