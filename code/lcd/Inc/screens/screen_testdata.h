/**
 * @file screen_testdata.h
 * @brief Заголовочный файл функций экрана ::ScreenTestData
 */
 
#ifndef SCREEN_TESTDATA_H_
#define SCREEN_TESTDATA_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

/** @brief Вызывается при переходе на экран ::ScreenTestData. */
void screen_testdata_on_enter (void);

/** @brief Вызывается при уходе с экрана ::ScreenTestData. */
void screen_testdata_on_exit (void);

/** @brief Рисует экран ::ScreenTestData; вызывается для каждой полосы кадра. */
void screen_testdata_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenTestData. 
 * @details Cancel возвращает к итогам.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_testdata_handle_event (InputEvent event);

/**
 * @brief Индекс проверки, выбранной в списке результатов.
 * @return uint8_t индекс проверки
 */
uint8_t screen_testdata_get_choosed_idx (void);

/**
 * @brief Запомнить индекс проверки, выбранной в списке результатов.
 * @param idx индекс проверки
 */
void screen_testdata_set_choosed_idx (const uint8_t idx);

/** @} */

#endif /* SCREEN_TESTDATA_H_ */