/**
 * @file mux.h
 * @brief Заголовочный файл функций управления мультиплексорами
 */
#ifndef MUX_H
#define MUX_H

#include "gpio.h"

/**
 * @defgroup COMMUTATOR_MUX Мультиплексоры
 * @brief Два мультиплексора линий данных (плюс и минус).
 * @ingroup COMMUTATOR
 */

/**
 * @addtogroup COMMUTATOR_MUX
 * @{
 */

/** @brief Адрес линии мультиплексора. */
typedef enum {
    ActiveLine1, /**< Выход мультиплексора №1 */
    ActiveLine2, /**< Выход мультиплексора №2 */
    ActiveLine3, /**< Выход мультиплексора №3 */
    ActiveLine4, /**< Выход мультиплексора №4 */
    ActiveLine5, /**< Выход мультиплексора №5 */
    ActiveLine6, /**< Выход мультиплексора №6 */
    ActiveLine7, /**< Выход мультиплексора №7 */
    ActiveLine8  /**< Выход мультиплексора №8 */
} MUX_ActiveLine;

/** @brief Выводы управления мультиплексором. */
typedef struct {
    const Pin_TypeDef *const Enable;  /**< Разрешение работы (активный уровень - низкий) */
    const Pin_TypeDef *const A;  /**< Адресный вход A (младший разряд) */
    const Pin_TypeDef *const B;  /**< Адресный вход B */
    const Pin_TypeDef *const C;  /**< Адресный вход C (старший разряд) */
} Multiplexer_TypeDef;

extern const Multiplexer_TypeDef MUX_POS;  ///< Мультиплексор плюсовой линии.
extern const Multiplexer_TypeDef MUX_NEG;  ///< Мультиплексор минусовой линии.

/**
 * @brief Выставить адрес линии на входах A, B, C мультиплексора.
 * @param mux мультиплексор
 * @param new_activeline номер линии
 */
void mux_set_active_line (const Multiplexer_TypeDef *mux, 
                          MUX_ActiveLine new_activeline);

/**
 * @brief Разрешить работу мультиплексора (EN в низкий уровень) и выждать 1 мкс.
 * @param mux мультиплексор
 */
void mux_enable_operation (const Multiplexer_TypeDef *mux);

/**
 * @brief Запретить работу мультиплексора и выждать 1 мкс.
 * @param mux мультиплексор
 */
void mux_disable_operation (const Multiplexer_TypeDef *mux);

/**
 * @brief Запретить работу мультиплексора без задержки (для аварийного пути).
 * @param mux мультиплексор
 * @ingroup FAULT_HANDLING
 */
void mux_forcedisable_operation (const Multiplexer_TypeDef *mux);

/** @} */

#endif /* MUX_H */