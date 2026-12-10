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
/** @brief Вызывается при уходе с экрана «Выбор серии». */
void screen_checkdevice_series_on_exit (void);
/** @brief Рисует экран «Выбор серии»; вызывается для каждой полосы кадра. */
void screen_checkdevice_series_render (void);
/**
 * @brief Разбирает событие ввода на экране «Выбор серии». Prev/Next двигают курсор, Enter открывает выбор группы (при смене серии группа и прибор сбрасываются), Cancel возвращает в главный экран.
 * @return следующий экран; текущий, если переход не нужен
 */
ScreenID screen_checkdevice_series_handle_event (InputEvent);

/** @} */
#endif /* SCREEN_CHECKDEVICE_SERIES_H_ */