/**
 * @file screen_generator_settings.h
 * @brief Заголовочный файл функций экрана ::ScreenGeneratorSettings
 */
 
#ifndef SCREEN_GENERATOR_SETTINGS_H_
#define SCREEN_GENERATOR_SETTINGS_H_

#include "screens.h"

/**
 * @addtogroup SCREENS_MANUAL
 * @{
 */

/** @brief Загрузить текущую уставку и выбрать старший разряд. */
void screen_generator_settings_on_enter(void);

/** @brief Вызывается при уходе с экрана ::ScreenGeneratorSettings. */
void screen_generator_settings_on_exit(void);

/** @brief Рисует экран ::ScreenGeneratorSettings; вызывается для каждой полосы кадра. */
void screen_generator_settings_render(void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenGeneratorSettings. 
 * @details Prev/Next меняют выбранный разряд уставки
 *          Enter переходит к следующему разряду, а после последнего применяет уставку; 
 *          Cancel возвращает в главный экран.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_generator_settings_handle_event(InputEvent event);

/** @} */

#endif /* SCREEN_GENERATOR_SETTINGS_H_ */