/**
 * @file dma.h
 * @brief Заголовочный файл функций контроллера прямого доступа к памяти (DMA)
 */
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

/** 
 * @brief Включить тактирование DMA1. 
 * @return bool Удалось ли инициализировать контроллер DMA
 * @note Всегда возвращает true, так как 
 *       в этой функции просто разрешается тактирование контроллера
 */
bool DMA1_SPI2_Init (void);

/**
 * @brief Настроить канал 4 (SPI2 RX) DMA1 на приём из SPI2 в память.
 * @param where_to_store адрес приёмного буфера
 * @param datanum число байт
 * @retval false при ошибке инициализации канала
 * @retval true при успешной инициализации канала
 */
bool DMA1_SPI2RX_Init (uint32_t where_to_store, uint32_t datanum);

/** 
 * @brief Разрешить прерывания TC и TE канала 4 (SPI2 RX)
 * @warning Вызывать только после DMA1_SPI2RX_Init()
 */
void DMA1_SPI2RX_AllowInterrupt (void);

/**
 * @brief Включить канал 4 (SPI2 RX) и отправить DMA-запрос в SPI2.
 * @retval false если канал уже включён или не включился за 500 мкс
 * @retval true если канал успешно включен и удалось отправить DMA-запрос в SPI2
 */
bool DMA1_SPI2RX_Start (void);

/**
 * @brief Выключить канал 4 (SPI2 RX).
 * @retval true если канал выключен (в том числе если уже был выключен)
 * @retval false если канал не выключился за 500 мкс
 */
bool DMA1_SPI2RX_Stop (void);

/** @brief Запретить прерывания канала 4 (SPI2 RX). */
void DMA1_SPI2RX_DenyInterrupt (void);

/**
 * @brief Вернуть канал 4 (SPI2 RX) в состояние после сброса.
 * @retval true при успехе
 * @retval false при провале
 */
bool DMA1_SPI2RX_DeInit (void);

/**
 * @brief Настроить канал 5 (SPI2 TX) DMA1 на передачу из памяти в SPI2.
 * @param where_to_get адрес передаваемых данных
 * @param datanum число байт
 * @retval false при ошибке инициализации канала
 * @retval true при успешной инициализации канала
 */
bool DMA1_SPI2TX_Init (uint32_t where_to_get, uint32_t datanum);

/** 
 * @brief Разрешить прерывания TC и TE канала 5 (SPI2 TX)
 * @warning Вызывать только после DMA1_SPI2TX_Init()
 */
void DMA1_SPI2TX_AllowInterrupt (void);

/**
 * @brief Включить канал 5 (SPI2 TX) и DMA-запрос в SPI2.
 * @retval false если канал уже включён или не включился за 500 мкс
 * @retval true если канал включен и DMA-запрос отправлен в SPI
 */
bool DMA1_SPI2TX_Start (void);

/**
 * @brief Выключить канал 5 (SPI2 TX).
 * @retval true если канал выключен (в том числе уже был)
 * @retval false если не выключился за 500 мкс
 */
bool DMA1_SPI2TX_Stop (void);

/** @brief Запретить прерывания канала 5 (SPI2 TX). */
void DMA1_SPI2TX_DenyInterrupt (void);

/**
 * @brief Вернуть канал 5 (SPI2 TX) в состояние после сброса.
 * @retval true при успехе
 * @retval false при провале
 */
bool DMA1_SPI2TX_DeInit (void);

/** @} */

#endif /* DMA_H */