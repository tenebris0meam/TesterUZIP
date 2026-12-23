/**
 * @file screen_testconfirm.h
 * @brief Заголовочный файл функций экрана ::ScreenTestConfirm
 */
 
#ifndef SCREEN_TESTCONFIRM_H_
#define SCREEN_TESTCONFIRM_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

/** @brief Вызывается при переходе на экран ::ScreenTestConfirm. */
void screen_testconfirm_on_enter (void);

/** @brief Вызывается при уходе с экрана ::ScreenTestConfirm. */
void screen_testconfirm_on_exit (void);

/** @brief Рисует экран ::ScreenTestConfirm; вызывается для каждой полосы кадра. */
void screen_testconfirm_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenTestConfirm. 
 * @details Cancel возвращает в главный экран; 
 *          Enter подтверждает тест: для щупов открывается ожидание замыкания, для остальных разъёмов - экран прогона.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_testconfirm_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_TESTCONFIRM_H_ */