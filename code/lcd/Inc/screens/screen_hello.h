/**
 * @file screen_hello.h
 * @brief Заголовочный файл функций экрана ::ScreenHello
 */
 
#ifndef SCREEN_HELLO_H_
#define SCREEN_HELLO_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_SYSTEM
 * @{
 */

/** @brief Вызывается при переходе на экран ::ScreenHello. */
void screen_hello_on_enter (void);

/** @brief Рисует экран ::ScreenHello; вызывается для каждой полосы кадра. */
void screen_hello_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenHello. Таймаут приветствия открывает выбор серии.
 * @param event Текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_hello_handle_event (InputEvent event);

/** @brief Вызывается при уходе с экрана ::ScreenHello. */
void screen_hello_on_exit (void);

/** @} */

#endif /* SCREEN_HELLO_H_ */