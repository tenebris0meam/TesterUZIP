#ifndef FLASH_H_
#define FLASH_H_

#include <stdbool.h>
#include <stdint.h>
#include "stm32f103xb.h"
#include "stm32f1xx.h"

/**
 * @defgroup CORE_FLASH Flash
 * @brief Стирание и запись внутренней Flash-памяти.
 * @ingroup CORE
 */
/**
 * @addtogroup CORE_FLASH
 * @{
 */
#define FLASH_PAGE_LEN (0x0400UL)  ///< Размер страницы Flash, байт.

/** @brief Результат операции с Flash. */
typedef enum {
    Flash_OK, 
    Flash_Busy, 
    Flash_ErrorProgramming,
    Flash_ErrorWriteProtection,
    Flash_ErrorLocked, 
    Flash_ErrorInvalidAlign, 
    Flash_ErrorInvalidAddress, 
    Flash_Timeout
} FlashStatus;

/**
 * @brief Снять защиту записи Flash ключами KEY1/KEY2.
 * @return ::Flash_OK или ::Flash_ErrorLocked
 */
FlashStatus flash_unlock (void);
/**
 * @brief Вернуть защиту записи Flash.
 * @return ::Flash_OK или ::Flash_ErrorLocked
 */
FlashStatus flash_lock (void);
/**
 * @brief Ждать сброса флага BSY.
 * @param timeout предельное время, мкс
 * @return ::Flash_OK или ::Flash_Timeout
 */
FlashStatus flash_wait_operation_ends (uint32_t timeout);
/**
 * @brief Стереть страницу Flash (FLASH_PAGE_LEN байт).
 * @param page_id номер страницы
 * @param timeout предельное время ожидания, мкс
 * @return ::Flash_OK или ::Flash_Timeout
 */
FlashStatus flash_erase_page (uint8_t page_id, uint32_t timeout);
/**
 * @brief Записать полуслово. Адрес должен быть чётным, ячейка - стёртой.
 * @param address адрес
 * @param data значение
 * @param timeout предельное время ожидания, мкс
 * @return ::Flash_OK или ::Flash_Timeout
 */
FlashStatus flash_write16 (void *address, uint16_t data, uint32_t timeout);
/**
 * @brief Записать буфер полусловами.
 * @param address адрес назначения
 * @param data источник
 * @param length длина, байт (чётная)
 * @param timeout предельное время ожидания на полуслово, мкс
 * @return ::Flash_OK или ::Flash_Timeout
 */
FlashStatus flash_write_buffer (void *address, void *data, uint32_t length, uint32_t timeout);
/**
 * @brief Прочитать буфер из Flash полусловами.
 * @param address адрес источника
 * @param data приёмник
 * @param length длина, байт (чётная)
 */
void flash_read_buffer (void *address, void *data, uint32_t length);
/**
 * @brief Проверить, что страница стёрта.
 * @param page_id номер страницы
 * @return true, если вся страница равна 0xFFFF
 */
bool flash_is_page_erased (uint8_t page_id);

/**
 * @brief Прочитать полуслово.
 * @param address адрес
 * @return значение
 */
static inline uint16_t flash_read16 (void *address) {
    return *(volatile uint16_t *)address;
}

/** @brief Прочитать регистр статуса Flash. */
static inline uint32_t flash_get_status_flags (void) {
    return READ_REG(FLASH->SR);
}

/** @brief Сбросить флаги EOP, WRPRTERR и PGERR. */
static inline void flash_clear_status_flags (void) {
    CLEAR_BIT(FLASH->SR, FLASH_SR_EOP | FLASH_SR_WRPRTERR | FLASH_SR_PGERR);
    return;
}

/**
 * @brief Номер страницы по адресу.
 * @param address адрес во Flash
 */
static inline uint8_t flash_get_page_number (void *address) {
    return (uint8_t)(((uint32_t)address - FLASH_BASE) / FLASH_PAGE_LEN);
}

/**
 * @brief Адрес начала страницы.
 * @param page_id номер страницы
 */
static inline void *flash_get_address (uint8_t page_id) {
    return (void *)(FLASH_BASE + page_id * FLASH_PAGE_LEN);
}

/** @} */
#endif /* FLASH_H_ */