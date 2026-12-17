#ifndef SCREEN_MULTIPOLE_COUNTDOWN_H_
#define SCREEN_MULTIPOLE_COUNTDOWN_H_

#include "screens.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

/** @brief Вызывается при переходе на экран «Отсчёт после замыкания щупов». */
void screen_multipole_countdown_on_enter(void);

/** @brief Вызывается при уходе с экрана «Отсчёт после замыкания щупов». */
void screen_multipole_countdown_on_exit(void);

/** @brief Рисует экран «Отсчёт после замыкания щупов»; вызывается для каждой полосы кадра. */
void screen_multipole_countdown_render(void);

/**
 * @brief Разбирает событие ввода на экране «Отсчёт после замыкания щупов».
 * @details Системное событие открывает экран прогона; 
 *          аппаратная ошибка - экран ошибки; 
 *          тройное Cancel отменяет тест.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_multipole_countdown_handle_event(InputEvent event);

/** @} */

#endif /* SCREEN_MULTIPOLE_COUNTDOWN_H_ */
