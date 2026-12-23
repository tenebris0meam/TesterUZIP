/**
 * @file commutator.h
 * @brief Модуль коммутатора
 */
#ifndef COMMUTATOR_H_
#define COMMUTATOR_H_

#include "params.h"
#include "relay.h"
#include "mux.h"

/**
 * @defgroup COMMUTATOR Коммутация
 * @brief Подключение испытуемого прибора к генератору: мультиплексоры и реле.
 * @see @ref commutator
 */

/**
 * @defgroup COMMUTATOR_LINES Линии и интерфейсы
 * @brief Выбор разъёма и линий, замыкание и размыкание коммутации.
 * @ingroup COMMUTATOR
 */

/**
 * @addtogroup COMMUTATOR_LINES
 * @{
 */

/** @brief Полюс линии: плюс или минус. */
enum Commutator_LineType {
    LineType_Negative, /**< Линия должна подключиться к отрицательному выводу генератора */
    LineType_Positive /**< Линия должна подключаться к положительному выводу генератора */
};

/** @brief Линия, подключаемая к полюсу генератора (нумерация с единицы). */
typedef enum {
    ActiveLine_None, /**< Ничего не подключено */
    ActiveLine_1,    /**< Probe_Red   || K1_1 || ETH_Tx+ */
    ActiveLine_2,    /**< Probe_Black || K1_2 || ETH_Tx- */
    ActiveLine_3,    /**<                K1_3 || ETH_Rx+ */
    ActiveLine_4,    /**<                K1_4 || ETH_BiDA */
    ActiveLine_5,    /**<                K1_5 || ETH_BiDB */
    ActiveLine_6,    /**<                        ETH_Rx- */
    ActiveLine_7,    /**<                        ETH_BiDC */
    ActiveLine_8,    /**<                        ETH_BiDD */
    ActiveLine_9     /**<                        ETH_PE */
} Commutator_ActiveLine;

/**
 * @brief Схема коммутации: какие реле и мультиплексоры за что отвечают.
 */
typedef struct {
    const Relay_TypeDef probe_ctrl;  /**< Реле щупов */
    const Relay_TypeDef eth_ctrl;  /**< Реле разъёма (RJ45 и клеммник K1) */
    const Multiplexer_TypeDef *const positive_datalines_ctrl;  /**< Мультиплексор плюсовой линии */
    const Multiplexer_TypeDef *const negative_datalines_ctrl;  /**< Мультиплексор минусовой линии */
    const Relay_TypeDef PE_positive_ctrl;  /**< Реле экрана RJ45 на плюсовой линии */
    const Relay_TypeDef PE_negative_ctrl;  /**< Реле экрана RJ45 на минусовой линии */
} Commutator_TypeDef;

extern const Commutator_TypeDef commutator;  ///< Схема коммутации платы.

/**
 * @brief Выбрать активный разъём.
 * @param new_active_interface щупы, RJ45 или K1
 */
void commutator_set_active_interface (Param_Connector new_active_interface);

/**
 * @brief Принять линию на полюс. Недопустимую для разъёма линию отвергает молча, поэтому результат проверяют через commutator_get_active_line().
 * @param new_line линия
 * @param line_type полюс: плюс или минус
 */
void commutator_set_active_line (Commutator_ActiveLine new_line, 
                                 enum Commutator_LineType line_type);

/**
 * @brief Какая линия принята коммутатором на указанный полюс.
 * @details commutator_set_active_line() отказывает молча: у щупов доступны
 *          только линии 1 и 2, у K1 - с 1 по 5. Процессор обязан
 *          убедиться, что коммутация в самом деле собрана, до того как подаст
 *          высокое напряжение, - для этого и нужен этот доступ.
 * @param line_type полюс: плюс или минус @ref Commutator_LineType
 * @return Commutator_ActiveLine номер линии, которая подключена к указанному полюсу
 */
Commutator_ActiveLine commutator_get_active_line (enum Commutator_LineType line_type);

/** @brief Замкнуть коммутацию для активного разъёма. Содержит ожидание срабатывания реле, из прерывания вызывать нельзя. */
void commutator_allow_commutation (void);

/** @brief Штатно разомкнуть коммутацию с ожиданием срабатывания реле. Из прерывания нельзя: для аварии есть commutator_forcedeny_commutation(). */
void commutator_deny_commutation (void);

/**
 * @brief Аварийно разомкнуть коммутацию. Без задержек, безопасно из прерывания.
 * @ingroup FAULT_HANDLING
 */
void commutator_forcedeny_commutation (void);

/** @} */

#endif /* COMMUTATOR_H_ */