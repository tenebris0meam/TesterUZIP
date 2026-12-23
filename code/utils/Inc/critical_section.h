/**
 * @file critical_section.h
 * @brief Заголовочный файл функций критической секции
 */
#ifndef CRITICAL_SECTION_H_
#define CRITICAL_SECTION_H_

#include "cmsis_compiler.h"
#include <stdbool.h>

/**
 * @defgroup UTILS_CRITSEC Критические секции
 * @brief Запрет и восстановление прерываний.
 * @ingroup UTILS
 */

/**
 * @addtogroup UTILS_CRITSEC
 * @{
 */

extern volatile uint32_t mask;  ///< Сохранённое значение @c PRIMASK.

/** 
 * @brief Войти в критическую секцию
 * @details Сохранить @c PRIMASK в общую переменную ::mask и запретить прерывания
 * @warning Вложенность не поддерживается: сохранённое значение одно на всех
 */
static inline void enter_critsec (void) {
    mask = __get_PRIMASK();
    __disable_irq();
    return;
}

/** 
 * @brief Выйти из критической секции
 * @details Восстановить @c PRIMASK из ::mask
 */
static inline void exit_critsec (void) {
    __set_PRIMASK(mask);
    return;
}

/** @} */

#endif /* CRITICAL_SECTION_H_ */