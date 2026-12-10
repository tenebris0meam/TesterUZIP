#ifndef DMA_H
#define DMA_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @defgroup CORE_DMA DMA1 для SPI2
 * @brief Каналы 4 (приём) и 5 (передача) для обмена по SPI2.
 * @ingroup CORE
 */
/**
 * @addtogroup CORE_DMA
 * @{
 */
/** @brief Включить тактирование DMA1. */
bool DMA1_SPI2_Init (void);

/**
 * @brief Настроить канал 4 DMA1 на приём из SPI2 в память.
 * @param where_to_store адрес приёмного буфера
 * @param datanum число байт
 * @return false при ошибке инициализации канала
 */
bool DMA1_SPI2RX_Init (uint32_t where_to_store, uint32_t datanum);
/** @brief Разрешить прерывания TC и TE канала 4. Вызывать только после DMA1_SPI2RX_Init(). */
void DMA1_SPI2RX_AllowInterrupt (void);
/**
 * @brief Включить канал 4 и запрос DMA в SPI2.
 * @return false, если канал уже включён или не включился за 500 мкс
 */
bool DMA1_SPI2RX_Start (void);
/**
 * @brief Выключить канал 4.
 * @return true, если канал выключен (в том числе уже был); false, если не выключился за 500 мкс
 */
bool DMA1_SPI2RX_Stop (void);
/** @brief Запретить прерывания канала 4. */
void DMA1_SPI2RX_DenyInterrupt (void);
/**
 * @brief Вернуть канал 4 в состояние после сброса.
 * @return true при успехе
 */
bool DMA1_SPI2RX_DeInit (void);

/**
 * @brief Настроить канал 5 DMA1 на передачу из памяти в SPI2.
 * @param where_to_get адрес передаваемых данных
 * @param datanum число байт
 * @return false при ошибке инициализации канала
 */
bool DMA1_SPI2TX_Init (uint32_t where_to_get, uint32_t datanum);
/** @brief Разрешить прерывания TC и TE канала 5. Вызывать только после DMA1_SPI2TX_Init(). */
void DMA1_SPI2TX_AllowInterrupt (void);
/**
 * @brief Включить канал 5 и запрос DMA в SPI2.
 * @return false, если канал уже включён или не включился за 500 мкс
 */
bool DMA1_SPI2TX_Start (void);
/**
 * @brief Выключить канал 5.
 * @return true, если канал выключен (в том числе уже был); false, если не выключился за 500 мкс
 */
bool DMA1_SPI2TX_Stop (void);
/** @brief Запретить прерывания канала 5. */
void DMA1_SPI2TX_DenyInterrupt (void);
/**
 * @brief Вернуть канал 5 в состояние после сброса.
 * @return true при успехе
 */
bool DMA1_SPI2TX_DeInit (void);

/** @} */
#endif /* DMA_H */