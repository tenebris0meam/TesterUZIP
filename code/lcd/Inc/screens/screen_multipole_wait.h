/**
 * @file screen_multipole_wait.h
 * @brief Заголовочный файл функций экрана ::ScreenMultiPoleWait
 */
 
#ifndef SCREEN_MULTIPOLE_WAIT_H_
#define SCREEN_MULTIPOLE_WAIT_H_

#include "screens.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

/** @brief Вызывается при переходе на экран ::ScreenMultiPoleWait. */
void screen_multipole_wait_on_enter(void);

/** @brief Вызывается при уходе с экрана ::ScreenMultiPoleWait. */
void screen_multipole_wait_on_exit(void);

/** @brief Рисует экран ::ScreenMultiPoleWait; вызывается для каждой полосы кадра. */
void screen_multipole_wait_render(void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenMultiPoleWait. 
 * @details Системное событие открывает отсчёт; 
 *          аппаратная ошибка - экран ошибки; 
 *          тройное Cancel отменяет тест.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_multipole_wait_handle_event(InputEvent event);

/** @} */

#endif /* SCREEN_MULTIPOLE_WAIT_H_ */