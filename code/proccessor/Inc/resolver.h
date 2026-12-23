/**
 * @file resolver.h
 * @brief Заголовочный файл резолвера
 */
#ifndef RESOLVER_H_
#define RESOLVER_H_

#include <stdint.h>

/**
 * @defgroup PROC_RESOLVER Резолвер обработчиков
 * @brief Режимы работы, тип компонента и подмена обработчиков состояний.
 * @ingroup PROCCESSOR
 */

/**
 * @addtogroup PROC_RESOLVER
 * @{
 */

/** @brief Режим работы тестера. */
typedef enum {
    CheckDevice, /**< Режим проверки устройства */
    CheckComponent, /**< Режим проверки компонента */
    Voltmeter, /**< Режим вольтметра */
    Ommeter, /**< Режим омметра */
    VoltageGenerator, /**< Режим генератора постоянного напряжения */
    Modes_Count /**< Служебное значение: количество режимов */
} Modes_TypeDef;

/** @brief Тип проверяемого компонента; от него зависят обработчики состояний ::Generation и ::HardwareFail. */
typedef enum {
    TransientVoltageSupressor, /**< Проверяемый компоенет - TVS-диод */
    Varistor, /**< Проверяемый компоенет - варистор */
    GasDischargeTube /**< Проверяемый компонент - газовый разрядник */
} ResolveType;

/** @brief Подключить обработчики состояний ::Generation и ::HardwareFail для газового разрядника. */
void resolver_set_GDT (void);

/** @brief Подключить обработчики состояний ::Generation и ::HardwareFail для TVS-диода и варистора. */
void resolver_set_TVS_VAR (void);

/**
 * @brief Подключить обработчики состояний выбранного режима (только при TESTER_MODES).
 * @param new_mode режим работы
 */
void resolver_set_new_mode (Modes_TypeDef new_mode);

/** @} */

#endif /* RESOLVER_H_ */