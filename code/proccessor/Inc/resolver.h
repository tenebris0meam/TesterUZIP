#ifndef RESOLVER_H_
#define RESOLVER_H_

#include <stdint.h>

/** @brief Режим работы тестера. */
typedef enum {
    CheckDevice,
    CheckComponent,
    Voltmeter, 
    Ommeter, 
    VoltageGenerator, 
    Modes_Count
} Modes_TypeDef;

/** @brief Тип проверяемого компонента; от него зависят обработчики Generation и HardwareFail. */
typedef enum {
    TransientVoltageSupressor, 
    Varistor, 
    GasDischargeTube
} ResolveType;

/** @brief Подключить обработчики Generation и HardwareFail для газового разрядника. */
void resolver_set_GDT (void);
/** @brief Подключить обработчики Generation и HardwareFail для TVS-диода и варистора. */
void resolver_set_TVS_VAR (void);
/**
 * @brief Подключить обработчики состояний выбранного режима (только при TESTER_MODES).
 * @param new_mode режим работы
 */
void resolver_set_new_mode (Modes_TypeDef new_mode);

#endif /* RESOLVER_H_ */