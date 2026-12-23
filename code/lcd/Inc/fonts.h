/**
 * @file fonts.h
 * @brief Заголовочный файл шрифтов
 */
 
#ifndef FONTS_H_
#define FONTS_H_

#include <stdint.h>

/**
 * @defgroup LCD_FONTS Шрифты и логотип
 * @brief Таблицы глифов и растр логотипа.
 * @ingroup LCD
 */

/**
 * @addtogroup LCD_FONTS
 * @{
 */

#define FONT_FIRST_CHAR (0x20)  ///< Код первого символа таблицы.
#define FONT_LAST_CHAR (0x7F)  ///< Код последнего символа таблицы.
#define FONT_CHAR_COUNT (FONT_LAST_CHAR + 1 - FONT_FIRST_CHAR)  ///< Число символов в таблице.
#define FONT_BYTES_PER_CHAR(width) (1 + 2*width)  ///< Байт на глиф: байт ширины и по 2 байта на колонку.

/** @brief Шрифт: размер знакоместа и таблицы глифов. */
typedef struct {
    uint8_t width_px;  /**< Ширина знакоместа, пикселей */
    uint8_t height_px;  /**< Высота знакоместа, пикселей */
    const uint8_t *font_cyr;  /**< Таблица с кириллицей в ASCII-кодах (docs/markdown/character_table.md) */
    const uint8_t *font_lat;  /**< Таблица с латиницей */
} Font_TypeDef;

extern const Font_TypeDef cgxyz;  ///< Шрифт 6x8.
extern const Font_TypeDef jetbrains;  ///< Шрифт JetBrains Mono (знакоместо 7x14).

/** @} */

#endif /* FONTS_H_ */