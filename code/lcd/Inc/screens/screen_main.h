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
/** @brief Вызывается при уходе с экрана «Главный». */
void screen_main_on_exit (void);
/** @brief Рисует экран «Главный»; вызывается для каждой полосы кадра. */
void screen_main_render (void);
/**
 * @brief Разбирает событие ввода на экране «Главный». Prev/Next двигают курсор, Enter открывает выбранный пункт: тест, выбор прибора или режимов; в режимах вольтметра и омметра Enter возвращает в меню режимов.
 * @return следующий экран; текущий, если переход не нужен
 */
ScreenID screen_main_handle_event (InputEvent);

/** @} */
#endif /* SCREEN_MAIN_H_ */