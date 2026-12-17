#ifndef SCREEN_GENERATOR_GENERATION_H_
#define SCREEN_GENERATOR_GENERATION_H_

#include "screens.h"

/**
 * @addtogroup SCREENS_MANUAL
 * @{
 */

/** @brief Вызывается при переходе на экран «Генерация». */
void screen_generator_generation_on_enter(void);

/** @brief Вызывается при уходе с экрана «Генерация». */
void screen_generator_generation_on_exit(void);

/** @brief Рисует экран «Генерация»; вызывается для каждой полосы кадра. */
void screen_generator_generation_render(void);

/**
 * @brief Разбирает событие ввода на экране «Генерация». 
 * @details Cancel останавливает генерацию и возвращает в главный экран.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_generator_generation_handle_event(InputEvent event);

/** @} */

#endif /* SCREEN_GENERATOR_GENERATION_H_ */