/**
 * @file relay.h
 * @brief Заголовочный файл функций управления реле
 */
#ifndef RELAY_H_
#define RELAY_H_

#include <stdbool.h>

/**
 * @defgroup COMMUTATOR_RELAY Реле
 * @brief Реле щупов, разъёма и экрана RJ45.
 * @ingroup COMMUTATOR
 */

/**
 * @addtogroup COMMUTATOR_RELAY
 * @{
 */

/** @brief Реле коммутации. */
typedef enum {
    RJ45Shield_Neg, /**< Реле управления подключением SHIELD к отрицательному выводу генератора */
    RJ45Shield_Pos, /**< Реле управления подключением SHIELD к положительному выводу генератора */
    ProbeEnable, /**< Реле управления подключением щупов к выводам генератора */
    RJ45Enable, /**< Реле управления подключением RJ-45 к выводам генератора */
    Relay_Count /**< Служебное значение: количество реле управления */
} Relay_TypeDef;

/**
 * @brief Состояние реле по внутреннему учёту.
 * @param relay какое реле нужно опросить
 * @return true, если реле включено
 */
bool relay_get_state (const Relay_TypeDef relay);

/**
 * @brief Переключить реле и выждать время срабатывания.
 * @warning Содержит delay_ms() на ::RELAY_SETTLE_TIME_MS мс. Из обработчика прерывания
 *          вызывать нельзя - для аварийного пути есть relay_force_off().
 * @param relay состояние какого реле нужно изменить
 * @param new_state состояние в которое нужно приветси указанное реле
 */
void relay_set_state (const Relay_TypeDef relay, bool new_state);

/**
 * @brief Обесточить реле немедленно, без ожидания.
 * @details Для аварийного пути: команда на реле уходит сразу, а время
 *          физического размыкания контактов процессор не ждёт - ему в этот
 *          момент есть чем заняться. Состояние в учёте помечается сразу,
 *          потому что команда уже отдана и обратного хода нет.
 * @param relay какое реле нужно немедленно выключить
 * @ingroup FAULT_HANDLING
 */
void relay_force_off (const Relay_TypeDef relay);

/**
 * @brief Обесточить все реле немедленно.
 * @ingroup FAULT_HANDLING
 */
void relay_force_off_all (void);

/** @} */

#endif /* RELAY_H_ */