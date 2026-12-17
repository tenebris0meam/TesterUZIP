#ifndef CONFIGURATOR_H_
#define CONFIGURATOR_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup CONFIG_VALIDATION Проверка блока конфигурации
 * @brief Проверка сигнатуры и содержимого блока во Flash; границы секции .config.
 * @ingroup CONFIG
 */

/**
 * @addtogroup CONFIG_VALIDATION
 * @{
 */

/** @brief Размер региона CONFIG во Flash (см. STM32F103XB_FLASH.ld). */
#define MAX_CONFIG_SIZE (0x2000UL)

/**
 * @brief Проверить блок конфигурации во Flash.
 * @details Разбора здесь нет: структуры конфигурации формирует на этапе сборки
 *          tools/minify_json.py, прошивка только убеждается, что блок на месте
 *          и его формат тот, который она понимает.
 * @retval true  конфигурация пригодна к использованию
 * @retval false сигнатура, версия или содержимое не годятся
 */
bool configurator_read_config (void);

/** 
 * @brief Рассчитать размер секции .config
 * @return uint32_t объём, занятый секцией .config во FLASH, байт
 */
uint32_t configurator_get_config_size (void);

/** @} */

#endif /* CONFIGURATOR_H_ */