#ifndef INA239_USER_H
#define INA239_USER_H

#include "ina239.h"

/**
 * @defgroup INA239_USER Инициализация под тестер
 * @brief Общий хэндл, начальная настройка INA239 и кадр запроса VBUS/VSHUNT для DMA.
 * @ingroup INA239
 */

/**
 * @addtogroup INA239_USER
 * @{
 */

/**
 * @brief Получить указатель на единственный хэндл INA239
 * @return INA239_Handle_t указатель на хэндл
 */
INA239_Handle_t *INA239_GetInstance (void);

/**
 * @brief Полная инициализация INA239
 * @details проверка ID, сброс, режим shutdown (50 мкс на канал, без усреднения), SHUNT_CAL = 0, защёлка ALERT
 * @retval true при успешной инициализации
 * @retval false при ошибке обмена или неверном ID
 * @mermaidfile ina239_maininit.mmd
 */
bool INA239_MainInit (void);

/**
 * @brief Прочитать режим АЦП.
 * @param[out] res прочитанный режим
 * @return INA239_Status_t статус чтения режима 
 * @retval INA239_Status_t::INA239_OK если режим успешно прочитан
 * @retval INA239_Status_t::INA239_ERROR_SPI если возникла ошибка шины SPI
 */
INA239_Status_t INA239_GetMode (INA239_Mode_t* res);

/**
 * @brief Установить режим АЦП, остальные поля ADC_CONFIG сохраняются.
 * @param new_mode новый режим
 * @return INA239_Status_t статус записи режима 
 * @retval INA239_Status_t::INA239_OK если режим успешно установлен
 * @retval INA239_Status_t::INA239_ERROR_SPI если возникла ошибка шины SPI
 */
INA239_Status_t INA239_SetMode (INA239_Mode_t new_mode);

/** @brief Длина кадра запроса и ответа INA239, байт. */
#define INA239_FRAME_SIZE (6)

extern const uint32_t request_size;  ///< Длина кадра запроса, байт.
extern const uint8_t request_vbus_and_current[];  ///< Кадр запроса: чтение регистров VBUS (0x05) и VSHUNT (0x04).
extern volatile uint32_t answer_size;  ///< Размер последнего ответа, байт.
extern volatile uint8_t answer_vbus_and_current[];  ///< Кадр ответа INA239; заполняется по DMA.
extern const uint32_t request_timeout;  ///< Таймаут обмена, мс.

/** @} */

#endif /* INA239_USER_H */