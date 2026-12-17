#ifndef SCREEN_HELLO_H_
#define SCREEN_HELLO_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_SYSTEM
 * @{
 */

/** @brief Вызывается при переходе на экран «Приветствие». */
void screen_hello_on_enter (void);

/** @brief Рисует экран «Приветствие»; вызывается для каждой полосы кадра. */
void screen_hello_render (void);

/**
 * @brief Разбирает событие ввода на экране «Приветствие». Таймаут приветствия открывает выбор серии.
 * @param event Текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_hello_handle_event (InputEvent event);

/** @brief Вызывается при уходе с экрана «Приветствие». */
void screen_hello_on_exit (void);

/** @} */

#endif /* SCREEN_HELLO_H_ */