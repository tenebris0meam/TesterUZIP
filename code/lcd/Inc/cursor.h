/**
 * @file cursor.h
 * @brief Заголовочный файл функций курсора
 */
 
#ifndef CURSOR_H_
#define CURSOR_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup LCD_CURSOR Курсор и списки
 * @brief Прямоугольники пунктов списка и состояние курсора.
 * @ingroup LCD
 */

/**
 * @addtogroup LCD_CURSOR
 * @{
 */

/** @brief Прямоугольник одного пункта списка на экране. */
typedef struct {
    uint8_t x;  /**< Левый край, пикселей */
    uint8_t y;  /**< Верхний край, пикселей */
    uint8_t w;  /**< Ширина, пикселей */
    uint8_t h;  /**< Высота, пикселей */
} OptionRect_TypeDef;

/** @brief Состояние курсора в списке. */
typedef struct {
    const OptionRect_TypeDef *options;  /**< Прямоугольники пунктов списка */
    uint8_t count;  /**< Число пунктов */
    uint8_t selected_index;  /**< Индекс выбранного пункта */
    uint8_t window_first;  /**< Индекс первого видимого пункта (прокрутка) */
} Cursor_TypeDef;

/**
 * @brief Установить курсор на список.
 * @param options прямоугольники пунктов
 * @param amount_options число пунктов
 * @param initial_index выбранный пункт (вне списка - 0)
 * @param first_item первый видимый пункт
 */
void cursor_init (const OptionRect_TypeDef *options, 
                  uint8_t amount_options, 
                  uint8_t initial_index, 
                  uint8_t first_item);

/**
 * @brief Выделить (malloc) массив прямоугольников строк рабочей области. Первая строка отдаётся под заголовок, вторая пропускается.
 * @param start_x_px левый край, пикселей
 * @param start_y_px верхний край, пикселей
 * @param workspace_width_px ширина области, пикселей
 * @param workspace_height_px высота области, пикселей
 * @param workspace_height_chars высота области, строк
 * @retval false если памяти нет
 * @retval true если инициализация опций успешна
 */
bool options_init (uint8_t start_x_px, 
                   uint8_t start_y_px, 
                   uint8_t workspace_width_px, 
                   uint8_t workspace_height_px,
                   uint8_t workspace_height_chars);

/**
 * @brief Сдвинуть курсор на один пункт.
 * @param direction меньше нуля - вверх, больше нуля - вниз
 * @retval true если курсор сдвинулся (для 0 всегда true)
 * @retval false если курсор не сдвинулся
 */
bool cursor_move (int8_t direction);

/**
 * @brief Прямоугольник выбранного пункта.
 * @return OptionRect_TypeDef прямоугольник или 0, если пункта нет или он вне видимой части
 */
const OptionRect_TypeDef *cursor_get_current_bounding_box (void);

/**
 * @brief Индекс выбранного пункта.
 * @return индекс в списке
 */
uint8_t cursor_get_current_selected_index (void);

/**
 * @brief Подсветить выбранный пункт короткого меню.
 * @details Годится там, где пунктов не больше ::CURSOR_VISIBLE_ROWS и каждый
 *          пункт стоит на своей строке. Для длинных списков с прокруткой
 *          использовать cursor_draw_highlight_row().
 */
void cursor_draw_highlight (void);

/**
 * @brief Подсветить строку экрана по её номеру, 0..::CURSOR_VISIBLE_ROWS-1.
 * @details Нужна для списков длиннее трёх пунктов: там номер выбранного
 *          элемента и номер строки на экране - разные вещи.
 * @param row номер строки, которую нужно подсветить (инвертировать)
 */
void cursor_draw_highlight_row (uint8_t row);

/**
 * @brief Номер первого видимого элемента списка при прокрутке.
 * @details Окно из ::CURSOR_VISIBLE_ROWS строк сдвигается так, чтобы выбранный
 *          элемент всегда оставался виден.
 * @return uint8_t номер опции, которая видна первой в списке прокрутки
 */
uint8_t cursor_get_window_first (void);

/**
 * @brief Изменить число видимых строк списка.
 * @param options_amount_new число строк
 */
void cursor_set_options_amount (uint8_t options_amount_new);

extern Cursor_TypeDef cursor;  ///< Курсор текущего списка.
extern OptionRect_TypeDef *options_strg;  ///< Прямоугольники строк рабочей области (создаются в options_init()).
extern uint8_t options_amount;  ///< Число строк списка, доступных курсору.

/** @} */

#endif /* CURSOR_H_ */