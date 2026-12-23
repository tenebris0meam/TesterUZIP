/**
 * @file params.h
 * @brief Модель конфигурации тестера.
 *
 * @details Все структуры конфигурации лежат во FLASH и генерируются на этапе
 *          сборки скриптом `tools/minify_json.py` из `config/new_config.json`.
 *          В ОЗУ не копируется ничего: ::params - это const-структура во FLASH,
 *          а имена представлены парой указателей @ref MyString внутрь пула строк,
 *          который лежит там же.
 */

#ifndef PARAMS_H_
#define PARAMS_H_

#include <stdint.h>

/**
 * @defgroup CONFIG Конфигурация приборов
 * @brief Каталог приборов во FLASH: структуры, доступ, проверка и генератор из JSON.
 * @see @ref configurator
 */

/**
 * @defgroup CONFIG_PARAMS Структуры конфигурации
 * @brief Типы и константы блока конфигурации.
 * @ingroup CONFIG
 */

/**
 * @defgroup CONFIG_ACCESS Доступ к конфигурации
 * @brief Функции чтения имён, диапазонов и параметров.
 * @ingroup CONFIG
 */

/**
 * @addtogroup CONFIG_PARAMS
 * @{
 */

/** @brief Максимальная длина имени устройства в символах */
#define MAX_NAME_SIZE (31)

/** @brief Сигнатура блока конфигурации: 'T','U','Z','P'. */
#define CONFIG_MAGIC (0x505A5554UL)

/** @brief Версия формата блока конфигурации. Поднимать при смене раскладки. */
#define CONFIG_VERSION (1UL)

/** @brief Разъём подключения прибора (JSON-ключ - `ConnectorID` в конфигурации `config/new_config.json`). */
typedef enum {
    Probe, /**< Щупы */
    RJ45,  /**< Патч-корд FTP */
    K1     /**< Кабель К1 */
} Param_Connector;

/**
 * @brief Ссылка на строку во FLASH.
 * @details Не завершена нулём: строка задана полуинтервалом [beg, end).
 */
typedef struct {
    const char *beg; /**< Указатель на начало строки */
    const char *end; /**< Указатель на конец строки */
} MyString;

/** 
 * @brief Рассчитать длину строки 
 * @param str строка @ref MyString
 * @return uint32_t размер строки в байтах без '\0' [beg, end)
 */
static inline uint32_t MyString_GetSize (const MyString *const str) {
    return ((uint32_t)(str->end - str->beg));
}

/** @brief Одна тестовая последовательность: пара коммутируемых линий. */
typedef struct {
    uint8_t input_pin; /**< Номер пина, куда подаётся напряжение */
    uint8_t output_pin; /**< Номер пина, откуда считывается ток */
} Params_TestSequence_TypeDef;

/** @brief Окно напряжения одной проверки. */
typedef struct {
    uint16_t min_voltage;  /**< Нижняя граница окна напряжения, В */
    uint16_t max_voltage;  /**< Верхняя граница окна напряжения, В */
} Params_TestParam_TypeDef;

/** @brief Шаг прибора: последовательность выводов и параметры теста. */
typedef struct {
    uint8_t seq_idx;  /**< Индекс в Params_TypeDef::sequences */

    /**
     * Индекс в массиве параметров теста нужного типа: 
     * - Params_TypeDef::test_params_type0
     * - Params_TypeDef::test_params_type1
     * - Params_TypeDef::test_params_type2
     */
    uint8_t test_param_idx;
} Params_TestSeq_TypeDef;

/** @brief Непрерывный диапазон позиций в плоском массиве. */
typedef struct {
    uint8_t begin_idx;  /**< Индекс первого элемента диапазона */
    uint8_t count;  /**< Число элементов в диапазоне */
} Params_Range_TypeDef;

/** @brief Описание одного испытуемого прибора. */
typedef struct {
    uint8_t seria_idx; /**< Индекс серии */
    uint8_t group_idx; /**< Индекс группы */
    uint8_t device_idx; /**< Индекс устройства */

    /** 
     * Указатель на тестовую последовательность 
     * для TVS-диодов в составе устройства
     */
    const Params_TestSeq_TypeDef *test_seqs_type0;
    uint8_t num_seqs_type0; /**< Количество тестовых последовательностей для TVS-диодов */

    /** 
     * Указатель на тестовую последовательность 
     * для варисторов в составе устройства
     */
    const Params_TestSeq_TypeDef *test_seqs_type1;
    uint8_t num_seqs_type1; /**< Количество тестовых последовательностей для варисторов */

    /** 
     * Указатель на тестовую последовательность 
     * для разрядников в составе устройства
     */
    const Params_TestSeq_TypeDef *test_seqs_type2;
    uint8_t num_seqs_type2; /**< Количество тестовых последовательностей для разрядников */
    uint8_t connector_id; /**< С помощью чего нужно проверять устройство @see Param_Connector */
} Params_Device_TypeDef;

/**
 * @brief Корень конфигурации.
 * @details Массивы, на которые ссылаются поля, лежат во FLASH сразу за
 *          структурой. Указатели - одинарные: таблиц указателей нет,
 *          индексация идёт прямо по массиву.
 */
typedef struct {
    uint32_t magic; /**< ::CONFIG_MAGIC - сигнатура конфигурации */
    uint32_t version; /**< ::CONFIG_VERSION - версия конфигурации */
    uint8_t series_count; /**< Общее количество серий в конфигурации */
    uint8_t groups_count; /**< Общее количество групп в конфигурации */
    uint8_t devices_count; /**< Общее количество устройств в конфигурации */
    uint8_t sequences_count; /**< Общее количество тестовых последовательностей в конфигурации */
    uint8_t test_params_count0; /**< Общее количество параметров теста для TVS-диодов в конфигурации */
    uint8_t test_params_count1; /**< Общее количество параметров теста для варисторов в конфигурации */
    uint8_t test_params_count2; /**< Общее количество параметров теста для разрядников в конфигурации */
    const MyString *series_names; /**< Массив имён серий */
    const MyString *groups_names; /**< Массив имён групп */
    const MyString *devices_names; /**< Массив имён устройств */
    const Params_TestSequence_TypeDef *sequences; /**< Массив тестовых последовательностей */
    const Params_TestParam_TypeDef *test_params_type0; /**< Массив парамтеров теста для TVS-диодов */
    const Params_TestParam_TypeDef *test_params_type1; /**< Массив параметров теста для варисторов */
    const Params_TestParam_TypeDef *test_params_type2; /**< Массив парамтеров теста для разрядников */
    const Params_Range_TypeDef *series_groups; /**< Описание вхождения групп в серии */
    const Params_Range_TypeDef *group_devices; /**< Описние вхождения устройств в группы */
    const Params_Device_TypeDef *devices; /**< Массив устройств */
} Params_TypeDef;

/**
 * @brief Сгенерированная конфигурация во FLASH.
 * @details Определена в сгенерированном `config_data.c`, секция `.config`.
 */
extern const Params_TypeDef params;

/** @} */

/**
 * @addtogroup CONFIG_ACCESS
 * @{
 */

/** 
 * @brief Получить общее количество серий
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @return uint8_t общее количество серий в конфигурации
 */
static inline uint8_t params_get_series_num (const Params_TypeDef *cfg) {
    return cfg->series_count;
}

/** 
 * @brief Получить общее количество групп
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @return uint8_t общее количество групп в конфигурации
 */
static inline uint8_t params_get_groups_num (const Params_TypeDef *cfg) {
    return cfg->groups_count;
}

/** 
 * @brief Получить общее количество устройств
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @return uint8_t общее количество устройств в конфигурации
 */
static inline uint8_t params_get_devices_num (const Params_TypeDef *cfg) {
    return cfg->devices_count;
}

/** 
 * @brief Получить общее количество тестовых последовательностей
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @return uint8_t общее количество тестовых последовательностей в конфигурации
 */
static inline uint8_t params_get_sequences_num (const Params_TypeDef *cfg) {
    return cfg->sequences_count;
}

/** 
 * @brief Получить общее количество параметров теста для TVS-диода 
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @return uint8_t общее количество параметров теста для TVS-диода
 */
static inline uint8_t params_get_testparams_num_for_TVS (const Params_TypeDef *cfg) {
    return cfg->test_params_count0;
}

/** 
 * @brief Получить общее количество параметров теста для варистора 
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @return uint8_t общее количество параметров теста для варистора
 */
static inline uint8_t params_get_testparams_num_for_VAR (const Params_TypeDef *cfg) {
    return cfg->test_params_count1;
}

/** 
 * @brief Получить общее количество параметров теста для газового разрядника 
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @return uint8_t общее количество параметров теста для разрядников
 */
static inline uint8_t params_get_testparams_num_for_GDT (const Params_TypeDef *cfg) {
    return cfg->test_params_count2;
}

/** 
 * @brief Получить имя серии
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param ser_idx Индекс серии
 * @return MyString* Указатель на имя серии
 * @warning Функция вернёт NULL, если @code ser_idx >= cfg->series_count @endcode
 */
static inline 
const MyString *params_get_seria_name (const Params_TypeDef *cfg, 
                                       uint8_t ser_idx) {
    return ((ser_idx < cfg->series_count) ? 
            &cfg->series_names[ser_idx] : 
            0);
}

/** 
 * @brief Получить имя группы
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param grp_idx Индекс группы
 * @return MyString* Указатель на имя группы
 * @warning Функция вернёт NULL, если @code grp_idx >= cfg->groups_count @endcode
 */
static inline 
const MyString *params_get_group_name (const Params_TypeDef *cfg, 
                                       uint8_t grp_idx) {
    return ((grp_idx < cfg->groups_count) ? 
            &cfg->groups_names[grp_idx] : 
            0);
}

/** 
 * @brief Получить имя устройства
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param dev_idx Индекс устройства
 * @return MyString* Указатель на имя устройства
 * @warning Функция вернёт NULL, если @code dev_idx >= cfg->devices_count @endcode
 */
static inline 
const MyString *params_get_device_name (const Params_TypeDef *cfg, 
                                        uint8_t dev_idx) {
    return ((dev_idx < cfg->devices_count) ? 
            &cfg->devices_names[dev_idx] : 
            0);
}

/** 
 * @brief Получить тестовую последовательность
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param seq_idx Индекс тестовой последовательности
 * @return Params_TestSequence_TypeDef* Указатель на тестовую последовательность
 * @warning Функция вернёт NULL, если @code seq_idx >= cfg->sequences_count @endcode
 */
static inline 
const Params_TestSequence_TypeDef *params_get_sequence (const Params_TypeDef *cfg, 
                                                        uint8_t seq_idx) {
    return ((seq_idx < cfg->sequences_count) ? 
            &cfg->sequences[seq_idx] : 
            0);
}

/** 
 * @brief Получить описание конкретного устройства
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param dev_idx Индекс устройства
 * @return Params_Device_TypeDef* Указатель на структуру описания устройства
 * @warning Функция вернёт NULL, если @code dev_idx >= cfg->devices_count @endcode
 */
static inline 
const Params_Device_TypeDef *params_get_device (const Params_TypeDef *cfg, 
                                                uint8_t dev_idx) {
    return ((dev_idx < cfg->devices_count) ? 
            &cfg->devices[dev_idx] : 
            0);
}

/** 
 * @brief Получить диапазон индексов групп, входящих в конкретную серию
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param seria_idx Индекс серии
 * @return Params_Range_TypeDef* Указатель на диапазон индексов групп, входящих в серию
 * @warning Функция вернёт NULL, если @code seria_idx >= cfg->series_count @endcode
 */
static inline 
const Params_Range_TypeDef *params_get_groups_in_seria (const Params_TypeDef *cfg, 
                                                        uint8_t seria_idx) {
    return ((seria_idx < cfg->series_count) ? 
            &cfg->series_groups[seria_idx] : 
            0);
}

/** 
 * @brief Получить диапазон индексов устройств, входящих в конкретную группу
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param group_idx Индекс группы
 * @return Params_Range_TypeDef* Указатель на диапазон индексов устройств, входящих в группу
 * @warning Функция вернёт NULL, если @code group_idx >= cfg->groups_count @endcode
 */
static inline 
const Params_Range_TypeDef *params_get_devices_in_group (const Params_TypeDef *cfg, 
                                                         uint8_t group_idx) {
    return ((group_idx < cfg->groups_count) ? 
            &cfg->group_devices[group_idx] : 
            0);
}

/** 
 * @brief Получить параметры теста для TVS-диода по индексу
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param test_idx Индекс параметров теста для TVS-диода
 * @return Params_TestParam_TypeDef* Указатель на параметры теста для TVS-диода
 * @warning Функция вернёт NULL, если @code test_idx >= cfg->test_params_count0 @endcode
 */
static inline
const Params_TestParam_TypeDef *params_get_test_params_for_TVS (const Params_TypeDef *cfg, 
                                                                uint8_t test_idx) {
    return ((test_idx < cfg->test_params_count0) ? 
            &cfg->test_params_type0[test_idx] : 
            0);
}

/** 
 * @brief Получить параметры теста для варистора по индексу
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param test_idx Индекс параметров теста для варистора
 * @return Params_TestParam_TypeDef* Указатель на параметры теста для варистора
 * @warning Функция вернёт NULL, если @code test_idx >= cfg->test_params_count1 @endcode
 */
static inline
const Params_TestParam_TypeDef *params_get_test_params_for_VAR (const Params_TypeDef *cfg, 
                                                                uint8_t test_idx) {
    return ((test_idx < cfg->test_params_count1) ? 
            &cfg->test_params_type1[test_idx] : 
            0);
}

/** 
 * @brief Получить параметры теста для газового разрядника по индексу
 * @param cfg Указатель на структуру параметров @ref Params_TypeDef
 * @param test_idx Индекс параметров теста для разрядника
 * @return Params_TestParam_TypeDef* Указатель на параметры теста для разрядника
 * @warning Функция вернёт NULL, если @code test_idx >= cfg->test_params_count2 @endcode
 */
static inline
const Params_TestParam_TypeDef *params_get_test_params_for_GDT (const Params_TypeDef *cfg, 
                                                                uint8_t test_idx) {
    return ((test_idx < cfg->test_params_count2) ? 
            &cfg->test_params_type2[test_idx] : 
            0);
}

/** @} */

#endif /* PARAMS_H_ */