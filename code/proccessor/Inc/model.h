/**
 * @file model.h
 * @brief Заголовочный файл модели проверки
 */

#ifndef MODEL_H_
#define MODEL_H_

#include "calc.h"
#include "params.h"
#include "resolver.h"

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup PROC_MODEL Модель проверки
 * @brief Выбор прибора, ход проверки и результаты прогона.
 * @ingroup PROCCESSOR
 */

/**
 * @addtogroup PROC_MODEL
 * @{
 */

/** @brief Разрядность масок результатов: столько позиций проверки помещается. */
#define MODEL_MAX_TESTS (32)

/** @brief Сколько пусков газового разрядника усредняется в одной проверке. */
#define MAX_TESTS_FOR_ONE_GDT 3

/** @brief Что выбрано пользователем на экранах настроек. */
typedef struct {
    uint8_t series_id; /**< Выбранный идентификатор серии */
    uint8_t group_id; /**< Выбранный идентификатор группы */
    uint8_t device_id; /**< Выбранный идентификатор устройства */
    Modes_TypeDef mode_id; /**< Выбранный идентификатор режима */
} TestConfig_TypeDef;

/** @brief Результат одной проверки, передаётся в model_handle_test_result(). */
typedef struct {
    CalcMetrics_TypeDef res; /**< данные проверки (теста): напряжение теста и ток устройства */
    uint8_t sequence_pos; /**< позиция проверки, 0..::MODEL_MAX_TESTS-1 */
    bool pass; /**< Пройден ли тест */
    uint8_t type; /**< Тип проверки @ref ResolveType */
} TestResult_TypeDef;

/** @brief Ход текущей проверки прибора. */
typedef struct {
    const Params_TestSequence_TypeDef *current_sequence; /**< Текущая тестовая последовательность */
    const Params_TestParam_TypeDef *current_test_params; /**< Текущие параметры теста */
    const Params_Device_TypeDef *current_device; /**< Текущее устройство */
    uint32_t done_mask; /**< Битовая маска выполненных проверок. Бит i: проверка i выполнена */
    uint32_t pass_mask; /**< Битовая маска пройденных проверок. Бит i: проверка i пройдена */
    uint8_t current_type; /**< Тип текущей проверки @ref ResolveType */
    uint8_t passed_cnt; /**< Количество пройденных тестов */
    uint8_t failed_cnt; /**< Количество проваленных тестов */
    bool fail_was; /**< Был ли проваленный тест */
} TestRuntime_TypeDef;

/** @brief Выбор оператора, применённый к текущему прибору. */
extern TestConfig_TypeDef test_config;

/** @brief Выбор на экранах настроек до подтверждения (применяется в model_select_device()). */
extern TestConfig_TypeDef test_config_dirty;

/** @brief Ход текущей проверки. */
extern TestRuntime_TypeDef test_runtime;

/** @brief Результаты прогона, по одному на позицию (выделяются malloc). */
extern TestResult_TypeDef *test_results;

/** 
 * @brief Проверить, выбрано ли какое-нибудь устройство
 * @retval true если устройство выбрано
 * @retval false если устройство не выбрано
 */
bool model_is_valid (void);

/** 
 * @brief Сменить проверяемый прибор и сбросить старые данные теста
 * @param device_idx идентификатор устройства в конфигурации
 */
void model_select_device (const uint8_t device_idx);

/** 
 * @brief Сменить режим работы устройства
 * @param new_mode новый режим работы устройства
 */
void model_change_mode (const Modes_TypeDef new_mode);

/** @brief Сбросить результаты, оставив выбранный прибор. */
void model_reset_results (void);

/** @brief Засчитать результат очередной проверки и перейти к следующей. */
void model_handle_test_result (void);

/** 
 * @brief Сколько всего проверок у выбранного прибора
 * @return uint8_t общее количество тестов у устройства
 */
uint8_t model_get_total_tests (void);

/** 
 * @brief Выполнена ли проверка с указанной позицией
 * @param pos номер теста в тестовой последовательности
 * @retval true если тест был выполнен
 * @retval false если тест не был выполнен
 */
bool model_is_test_done (const uint8_t pos);

/** 
 * @brief Пройдена ли проверка с указанной позицией
 * @param pos номер теста в тестовой последователности
 * @retval true если тест был пройден
 * @retval false если тест был провален
 */
bool model_is_test_passed (const uint8_t pos);

/** 
 * @brief Провалена ли проверка с указанной позицией (выполнена и не пройдена)
 * @param pos номер теста в тестовой последовательности
 * @retval true если тест был провален
 * @retval false если тест был пройден
 */
bool model_is_test_failed (const uint8_t pos);

/** 
 * @brief Получить тестовую последовательность, соответствующую позиции проверки. 
 * @param pos позиция проверки (номер теста в тестовой последовательности)
 * @param type тип проверки @ref ResolveType
 * @return Params_TestSequence_TypeDef указатель на тестовую последовательность
 * @warning функция может вернуть NULL, если
 *          - не выбрано устройство
 *          - номер позиции @c pos выходит за пределы количества проверок для данного типа проверки
 *          - в @c type передано значение, не являющееся @ref ResolveType
 */
const Params_TestSequence_TypeDef *model_get_sequence_at (const uint8_t pos, const ResolveType type);

/** 
 * @brief Получить параметры теста, соответствующие позиции проверки. 
 * @param pos позиция проверки (номер теста в тестовой последовательности)
 * @param type тип проверки @ref ResolveType
 * @return Params_TestParam_TypeDef указатель на структуру параметров теста
 * @warning функция может вернуть NULL, если
 *          - не выбрано устройство
 *          - номер позиции @c pos выходит за пределы количества проверок для данного типа проверки
 *          - в @c type передано значение, не являющееся @ref ResolveType
 */
const Params_TestParam_TypeDef *model_get_testparams_at (const uint8_t pos, const ResolveType type);

/** 
 * @brief Навести current_sequence на проверку с указанной позицией
 * @param pos номер проверки в тестовой последовательности
 */
void model_point_to (const uint8_t pos);

/** 
 * @brief Выделить и обнулить массив результатов прогона
 * @param num_tests количетво тестов, под результаты которых необходимо выделить память
 * @retval true если выделение памяти успешно
 * @retval false если памяти нет или проверок слишком много
 */
bool model_alloc_test_results (const uint8_t num_tests);

/** @brief Освободить массив результатов. */
void model_dealloc_test_results (void);

/** 
 * @brief Сохранить текущие метрики calc в результат очередной позиции
 * @param type тип проверки @ref ResolveType
 */
void model_remember_result (const ResolveType type);

/** @} */

#endif /* MODEL_H_ */