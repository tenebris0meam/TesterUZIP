#ifndef SCREEN_TESTDENIED_H_
#define SCREEN_TESTDENIED_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

/** @brief Запустить таймер показа экрана. */
void screen_testdenied_on_enter (void);

/** @brief Вызывается при уходе с экрана «Тест отменён». */
void screen_testdenied_on_exit (void);

/** @brief Рисует экран «Тест отменён»; вызывается для каждой полосы кадра. */
void screen_testdenied_render (void);

/**
 * @brief Разбирает событие ввода на экране «Тест отменён». По таймауту возвращает в главный экран.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_testdenied_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_TESTDENIED_H_ */