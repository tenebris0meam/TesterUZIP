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
    Flash_OK, /**< Операция выполнена */
    Flash_Busy, /**< FLASH занят другой опреацией */
    Flash_ErrorProgramming, /**< Ошибка записи во FLASH */
    Flash_ErrorWriteProtection, /**< Установлена защита от записи */
    Flash_ErrorLocked, /**< Попытка выполнения операции на заблокированном FLASH */
    Flash_ErrorInvalidAlign, /**< Ошибка выравнивания */
    Flash_ErrorInvalidAddress, /**< В функцию передан не-адрес */
    Flash_Timeout /**< Вышло время ожидания выполнения операции */
} FlashStatus;

/**
 * @brief Снять защиту записи Flash ключами KEY1/KEY2.
 * @return FlashStatus статус выполнения операции
 * @retval FlashStatus::Flash_OK блокировка FLASH снята (в том числе если FLASH уже был разблокирован)
 * @retval FlashStatus::Flash_ErrorLocked блокировка FLASH не снята
 */
FlashStatus flash_unlock (void);

/**
 * @brief Вернуть защиту записи Flash.
 * @return FlashStatus статус выполнения операции
 * @retval FlashStatus::Flash_OK блокировка FLASH включена (в том числе если FLASH уже был заблокирован)
 * @retval FlashStatus::Flash_ErrorLocked блокировка FLASH не включена
 */
FlashStatus flash_lock (void);

/**
 * @brief Ждать сброса флага BSY
 * @param timeout предельное время, мкс
 * @return FlashStatus статус выполнения операции
 * @retval FlashStatus::Flash_OK флаг @c BSY был снят до истечения таймаута
 * @retval FlashStatus::Flash_Timeout флаг @c BSY не был снят
 */
FlashStatus flash_wait_operation_ends (uint32_t timeout);

/**
 * @brief Стереть страницу Flash (FLASH_PAGE_LEN байт).
 * @param page_id номер страницы
 * @param timeout предельное время ожидания, мкс
 * @return FlashStatus статус выполнения операции
 * @retval FlashStatus::Flash_OK страница была успешно стёрта
 * @retval FlashStatus::Flash_Timeout страница не была стёрта за @c timeout мкс
 */
FlashStatus flash_erase_page (uint8_t page_id, uint32_t timeout);

/**
 * @brief Записать полуслово во FLASH
 * @param address адрес
 * @param data значение для записи во FLASH
 * @param timeout предельное время ожидания, мкс
 * @return FlashStatus статус выполнения операции
 * @retval FlashStatus::Flash_OK полуслово успешно записано
 * @retval FlashStatus::Flash_Timeout полуслово не было записано за @c timeout мкс
 * @note Адрес должен быть чётным, а ячейка для записи - стёртой
 */
FlashStatus flash_write16 (void *address, uint16_t data, uint32_t timeout);

/**
 * @brief Записать буфер полусловами.
 * @param address начальный адрес для записи
 * @param data источник данных для записи
 * @param length длина массива @c data , байт
 * @param timeout предельное время ожидания на полуслово, мкс
 * @return FlashStatus статус выполнения операции
 * @retval FlashStatus::Flash_OK переданный массив записан по указанному адресу
 * @retval FlashStatus::Flash_Timeout время ожидания записи полуслова истекло
 * @note Адрес и длина массива должны быть чётными
 */
FlashStatus flash_write_buffer (void *address, void *data, uint32_t length, uint32_t timeout);

/**
 * @brief Прочитать буфер из FLASH полусловами.
 * @param[in] address начальный адрес для чтения
 * @param[out] data приёмник
 * @param length длина запрашиваемых данных, байт
 * @note Адрес и длина массива должны быть чётными
 */
void flash_read_buffer (void *address, void *data, uint32_t length);

/**
 * @brief Проверить, что страница стёрта.
 * @param page_id номер страницы
 * @return bool состояние страницы
 * @retval true если все биты на странице равны единице
 * @retval false если есть хотя-бы один бит, равный нулю
 */
bool flash_is_page_erased (uint8_t page_id);

/**
 * @brief Прочитать полуслово
 * @param address адрес
 * @return uint16_t прочитанное из FLASH значение
 */
static inline uint16_t flash_read16 (void *address) {
    return *(volatile uint16_t *)address;
}

/** 
 * @brief Прочитать регистр статуса FLASH
 * @return uint32_t регистр статуса SR
 */
static inline uint32_t flash_get_status_flags (void) {
    return READ_REG(FLASH->SR);
}

/** @brief Сбросить флаги EOP, WRPRTERR и PGERR. */
static inline void flash_clear_status_flags (void) {
    CLEAR_BIT(FLASH->SR, FLASH_SR_EOP | FLASH_SR_WRPRTERR | FLASH_SR_PGERR);
    return;
}

/**
 * @brief Получить номер страницы FLASH по адресу
 * @param address адрес во FLASH
 * @return uint8_t номер (индекс) страницы FLASH
 * @warning В качестве address передавать только валидные адреса FLASH
 *          иначе функция может вернуть несуществующий индекс страницы FLASH
 */
static inline uint8_t flash_get_page_number (void *address) {
    return (uint8_t)(((uint32_t)address - FLASH_BASE) / FLASH_PAGE_LEN);
}

/**
 * @brief Получить адрес начала страницы по индексу страницы
 * @param page_id номер (индекс) страницы
 * @return void* Указатель на первый адрес на указанном номере страницы FLASH
 * @warning в качестве page_id передавать только валидные индексы страниц
 *          иначе функция может вернуть адрес вне блока FLASH-памяти
 */
static inline void *flash_get_address (uint8_t page_id) {
    return (void *)(FLASH_BASE + page_id * FLASH_PAGE_LEN);
}

/** @} */

#endif /* FLASH_H_ */