/**
 * @file screen_main.h
 * @brief Заголовочный файл функций экрана ::ScreenMain
 */
 
#ifndef SCREEN_MAIN_H_
#define SCREEN_MAIN_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_SYSTEM
 * @{
 */

/** @brief Установить курсор главного меню под текущий режим. */
void screen_main_on_enter (void);

/** @brief Вызывается при уходе с экрана ::ScreenMain. */
void screen_main_on_exit (void);

/** @brief Рисует экран ::ScreenMain; вызывается для каждой полосы кадра. */
void screen_main_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenMain. 
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_main_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_MAIN_H_ */