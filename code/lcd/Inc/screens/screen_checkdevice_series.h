/**
 * @file screen_checkdevice_series.h
 * @brief Заголовочный файл функций экрана ::ScreenCheckdeviceSeries
 */

#ifndef SCREEN_CHECKDEVICE_SERIES_H_
#define SCREEN_CHECKDEVICE_SERIES_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_SELECTION
 * @{
 */

/** @brief Скопировать выбор оператора и установить курсор на выбранную серию. */
void screen_checkdevice_series_on_enter (void);

/** @brief Вызывается при уходе с экрана ::ScreenCheckdeviceSeries. */
void screen_checkdevice_series_on_exit (void);

/** @brief Рисует экран ::ScreenCheckdeviceSeries; вызывается для каждой полосы кадра. */
void screen_checkdevice_series_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenCheckdeviceSeries. 
 * @details Prev/Next двигают курсор
 *          Enter открывает выбор группы (при смене серии группа и прибор сбрасываются)
 *          Cancel возвращает в главный экран.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_checkdevice_series_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_CHECKDEVICE_SERIES_H_ */