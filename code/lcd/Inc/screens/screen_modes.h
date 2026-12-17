#ifndef SCREEN_MODES_H_
#define SCREEN_MODES_H_

#include "screens.h"
#include "input_events.h"

/**
 * @addtogroup SCREENS_SELECTION
 * @{
 */

/** @brief Установить курсор на текущий режим. */
void screen_modes_on_enter (void);

/** @brief Рисует экран «Выбор режима»; вызывается для каждой полосы кадра. */
void screen_modes_render (void);

/** @brief Вызывается при уходе с экрана «Выбор режима». */
void screen_modes_on_exit (void);

/**
 * @brief Разбирает событие ввода на экране «Выбор режима». 
 * @details Prev/Next двигают курсор
 *          Enter применяет режим (для вольтметра и омметра сразу запускает измерение)
 *          Cancel возвращает в главный экран.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_modes_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_MODES_H_ */