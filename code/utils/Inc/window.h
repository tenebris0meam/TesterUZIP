/**
 * @file window.h
 * @brief Заголовочный файл функций оконного буфера
 */
#ifndef MEDIAN_FILTER_H_
#define MEDIAN_FILTER_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup UTILS_WINDOW Скользящее окно
 * @brief Окно фиксированного числа элементов.
 * @ingroup UTILS
 */

/**
 * @addtogroup UTILS_WINDOW
 * @{
 */

/** @brief Окно фиксированного числа элементов в линейном буфере. */
typedef struct {
    uint32_t beg; /**< Смещение первого элемента, байт */
    uint32_t end; /**< Смещение конца данных, байт */
    uint32_t cnt; /**< Число элементов в окне */
    uint32_t num_elements; /**< Ёмкость окна, элементов */
    uint32_t element_size; /**< Размер элемента, байт */
    void *buf; /**< Буфер под элементы */
} Window_TypeDef;

/**
 * @brief Привязать окно к буферу и очистить его.
 * @param hfilt указатель на неинициализированную структуру окна @ref Window_TypeDef
 * @param el_size размер одного элемента буфера
 * @param num_el количество элементов в буфере
 * @param buffer указатель на буфер
 */
void window_init (Window_TypeDef *hfilt, 
                  uint32_t el_size, 
                  uint32_t num_el, 
                  void *buffer);

/**
 * @brief Добавить элемент в окно
 * @note Если окно заполнено, самый старый элемент вытесняется.
 * @param hfilt указатель на инициализированную структуру окна @ref Window_TypeDef
 * @param element указатель на добавляемый элемент
 */
void window_push (Window_TypeDef *hfilt, void *element);

/**
 * @brief Извлечь самый старый элемент окна.
 * @param hfilt указатель на инициализированную структуру окна @ref Window_TypeDef
 * @param[out] element приёмник элемента
 */
void window_pop (Window_TypeDef *hfilt, void *element);

/**
 * @brief Обнулить буфер и сбросить счётчики окна.
 * @param hfilt указатель на инициализированную структуру окна @ref Window_TypeDef
 */
void window_clear (Window_TypeDef *hfilt);

/**
 * @brief Очистить окно, буфер и отвязать буфер от окна.
 * @param hfilt указатель на инициализированную структуру окна @ref Window_TypeDef
 */
void window_reset (Window_TypeDef *hfilt);

/** @} */

#endif /* MEDIAN_FILTER_H_ */