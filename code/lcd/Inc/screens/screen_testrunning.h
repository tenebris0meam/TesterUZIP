/**
 * @file screen_testrunning.h
 * @brief Заголовочный файл функций экрана ::ScreenTestRunning
 */
 
#ifndef SCREEN_TESTRUNNING_H_
#define SCREEN_TESTRUNNING_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

/** @brief Вызывается при переходе на экран ::ScreenTestRunning. */
void screen_testrunning_on_enter (void);

/** @brief Вызывается при уходе с экрана ::ScreenTestRunning. */
void screen_testrunning_on_exit (void);

/** @brief Рисует экран ::ScreenTestRunning; вызывается для каждой полосы кадра. */
void screen_testrunning_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenTestRunning. 
 * @details Аппаратная ошибка открывает экран ошибки; 
 *          системное событие - ожидание щупов;
 *          завершение прогона - итоги;
 *          тройное Cancel отменяет тест.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_testrunning_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_TESTRUNNING_H_ */