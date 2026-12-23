/**
 * @file linker_symbols.h
 * @brief Границы секции `.config`, расставляемые скриптом линковщика.
 * @details Секция `.config` лежит в отдельном регионе FLASH (см. `STM32F103XB_FLASH.ld`) и содержит
 *          сгенерированные структуры конфигурации. Символы нужны только для
 *          диагностики: посчитать занятый объём или CRC.
 */

#ifndef __LINKER_SYMBOLS_H
#define __LINKER_SYMBOLS_H

/**
 * @addtogroup CONFIG_VALIDATION
 * @{
 */

/** @brief Начало секции `.config` (символ линковщика). */
extern char _sconfig[];

/** @brief Конец секции `.config` (символ линковщика). */
extern char _econfig[];

/** @} */

#endif // __LINKER_SYMBOLS_H
