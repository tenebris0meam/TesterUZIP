/**
 * @file strbuf.h
 * @brief Заголовочный файл функций построителя строк
 */
#ifndef STRBUF_H_
#define STRBUF_H_

#include <stdint.h>

/**
 * @defgroup UTILS_STRBUF Построитель строк
 * @brief Сборка строк с проверкой границ буфера.
 * @ingroup UTILS
 */

/**
 * @addtogroup UTILS_STRBUF
 * @{
 */

/**
 * @brief Построитель строк с проверкой границ буфера.
 * @details Замена sprintf/strcpy/strcat для отрисовки экранов.
 */
typedef struct {
    char *buf; /**< указатель на буфер построителя */
    uint32_t size; /**< полный размер буфера построителя, включая место под '\0' */
    uint32_t len; /**< текущая длина строки без '\0' */
} StrBuf_TypeDef;

/**
 * @brief Привязать построитель к буферу и очистить строку.
 * @param[in,out] sb указатель на неинициализированную структуру построителя @ref StrBuf_TypeDef
 * @param buffer указатель на буфер построителя
 * @param size полный размер буфера построителя (>= 1)
 */
void strbuf_init (StrBuf_TypeDef *sb, char *buffer, uint32_t size);

/** 
 * @brief Очистить построитель
 * @details Заполняет нулями буфер построителя, не изменяя его
 * @param[in,out] sb указатель на инициализированную структуру построителя @ref StrBuf_TypeDef
 * @warning Эту функцию можно вызвывать только после strbuf_init()
 */
void strbuf_clear (StrBuf_TypeDef *sb);

/** 
 * @brief Дописать один символ
 * @param[in,out] sb указатель на инициализированную структуру построителя @ref StrBuf_TypeDef
 * @param c символ, который нужно дописать
 * @note Символ будет отброшен, если места в буфере построителя не хватает
 * @warning Эту функцию можно вызвывать только после strbuf_init()
 */
void strbuf_char (StrBuf_TypeDef *sb, char c);

/** 
 * @brief Дописать строку, завершённую нулём
 * @param[in,out] sb указатель на инициализированную структуру построителя @ref StrBuf_TypeDef
 * @param str указатель на буфер источника
 * @note Если оставшееся свободное место в буфере построителя
 *       меньше длины строки источника, то функция
 *       отбросит символы, не помещающиеся в буфер построителя
 * @warning Эту функцию можно вызвывать только после strbuf_init()
 */
void strbuf_str (StrBuf_TypeDef *sb, const char *str);

/**
 * @brief Дописать не более len символов из str.
 * @details Источник может лежать во Flash и не быть завершён нулём
 *          (так устроен MyString из конфигуратора).
 * @param[in,out] sb указатель на инициализированную структуру построителя @ref StrBuf_TypeDef
 * @param str указатель на буфер источника
 * @param len полный размер буфера (>= 1)
 * @note Если оставшееся свободное место в буфере построителя 
 *       меньше длины строки источника, то функция
 *       отбросит символы, не помещающиеся в буфер построителя
 * @warning Эту функцию можно вызвывать только после strbuf_init()
 */
void strbuf_strn (StrBuf_TypeDef *sb, const char *str, uint32_t len);

/**
 * @brief Дописать беззнаковое число в десятичном виде
 * @param[in,out] sb указатель на инициализированную структуру построителя @ref StrBuf_TypeDef
 * @param val значение, которое нужно дописать в виде строки
 * @param min_digits минимальное число разрядов, слева дополняется нулями
 *                   (min_digits = 3 даёт поведение "%03u", 0 или 1 - "%u")
 * @warning Эту функцию можно вызвывать только после strbuf_init()
 */
void strbuf_u32 (StrBuf_TypeDef *sb, uint32_t val, uint8_t min_digits);

/** 
 * @brief Получить из StrBuf_TypeDef указатель на си-строку
 * @param[in,out] sb указатель на инициализированную структуру построителя @ref StrBuf_TypeDef
 * @return char* указатель на си-строку
 * @warning Эту функцию можно вызвывать только после strbuf_init()
 */
static inline char *strbuf_cstr (StrBuf_TypeDef *sb) {
    return sb->buf;
}

/** @} */

#endif /* STRBUF_H_ */