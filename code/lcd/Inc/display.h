/**
 * @file display.h
 * @brief Модуль дисплея
 */
 
#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "screens.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup LCD_DISPLAY Дисплей и события ввода
 * @brief Смена экранов, отрисовка и формирование событий ввода.
 * @ingroup LCD
 */

/**
 * @addtogroup LCD_DISPLAY
 * @{
 */

/** @brief Политика обновления дисплея. */
typedef enum {
    DisplayUpdateEnable, /**< Обновление экрана разрешено */
    DisplayUpdateSuspended /**< Обновление экрана приостановлено */
} DisplayUpdatePolicy;

/**
 * @brief Инициализировать LCD, шрифт, рабочую область, строковый буфер и список строк; запускает показ приветствия.
 * @retval false если не хватило памяти
 * @retval true если инициализация дисплея успешна
 */
bool display_init (void);

/**
 * @brief Получить идентификатор текущего экрана
 * @return ScreenID идентификатор экрана
 */
ScreenID display_get_current_screen (void);

/** @brief Шаг дисплея в главном цикле: разбор событий ввода, смена экрана и отрисовка всех полос (если обновление не приостановлено). */
void display_routine (void);

/**
 * @brief Разрешить или приостановить отрисовку.
 * @param new_policy политика обновления
 */
void display_set_updatepolicy (const DisplayUpdatePolicy new_policy);

/** @} */

#endif /* DISPLAY_H_ */