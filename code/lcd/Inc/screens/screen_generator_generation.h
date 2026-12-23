/**
 * @file screen_generator_generation.h
 * @brief Заголовочный файл функций экрана ::ScreenGeneratorGeneration
 */
 
#ifndef SCREEN_GENERATOR_GENERATION_H_
#define SCREEN_GENERATOR_GENERATION_H_

#include "screens.h"

/**
 * @addtogroup SCREENS_MANUAL
 * @{
 */

/** @brief Вызывается при переходе на экран ::ScreenGeneratorGeneration. */
void screen_generator_generation_on_enter(void);

/** @brief Вызывается при уходе с экрана ::ScreenGeneratorGeneration. */
void screen_generator_generation_on_exit(void);

/** @brief Рисует экран ::ScreenGeneratorGeneration; вызывается для каждой полосы кадра. */
void screen_generator_generation_render(void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenGeneratorGeneration. 
 * @details Cancel останавливает генерацию и возвращает в главный экран.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_generator_generation_handle_event(InputEvent event);

/** @} */

#endif /* SCREEN_GENERATOR_GENERATION_H_ */