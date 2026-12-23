/**
 * @file screen_multipole_countdown.h
 * @brief Заголовочный файл функций экрана ::ScreenMultiPoleCountdown
 */
 
#ifndef SCREEN_MULTIPOLE_COUNTDOWN_H_
#define SCREEN_MULTIPOLE_COUNTDOWN_H_

#include "screens.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

/** @brief Вызывается при переходе на экран ::ScreenMultiPoleCountdown. */
void screen_multipole_countdown_on_enter(void);

/** @brief Вызывается при уходе с экрана ::ScreenMultiPoleCountdown. */
void screen_multipole_countdown_on_exit(void);

/** @brief Рисует экран ::ScreenMultiPoleCountdown; вызывается для каждой полосы кадра. */
void screen_multipole_countdown_render(void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenMultiPoleCountdown.
 * @details Системное событие открывает экран прогона; 
 *          аппаратная ошибка - экран ошибки; 
 *          тройное Cancel отменяет тест.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_multipole_countdown_handle_event(InputEvent event);

/** @} */

#endif /* SCREEN_MULTIPOLE_COUNTDOWN_H_ */
