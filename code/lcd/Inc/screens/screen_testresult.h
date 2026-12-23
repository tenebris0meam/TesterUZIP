/**
 * @file screen_testresult.h
 * @brief Заголовочный файл функций экрана ::ScreenTestResult
 */
 
#ifndef SCREEN_TESTRESULT_H_
#define SCREEN_TESTRESULT_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

/** @brief Установить курсор на ранее выбранную проверку. */
void screen_testresult_on_enter (void);

/** @brief Вызывается при уходе с экрана ::ScreenTestResult. */
void screen_testresult_on_exit (void);

/** @brief Рисует экран ::ScreenTestResult; вызывается для каждой полосы кадра. */
void screen_testresult_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenTestResult. 
 * @details Первый Enter включает курсор;
 *          Prev/Next листают проверки, Enter открывает данные проверки;
 *          Cancel выключает курсор, повторный возвращает в главный экран.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_testresult_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_TESTRESULT_H_ */