/**
 * @file pwr.h
 * @brief Заголовочный файл функций управления питанием
 */
#ifndef POWER_MANAGER_H_
#define POWER_MANAGER_H_

#include <stdbool.h>
#include <stdint.h>

/**
 * @defgroup CORE_PWR PWR
 * @brief Управление питанием
 * @ingroup CORE
 */

/**
 * @addtogroup CORE_PWR 
 * @{
 */

/** @brief Время простоя до ухода в сон, минут */
#define SLEEP_TIME_MIN (3U)

extern volatile uint8_t cnt_minutes; ///< количество минут бездействия, можно изменять из прерывания

/** 
 * @brief Инициализация: настройка EXTI для кнопок, сброс таймера активности 
 * @retval true если инициализация управления питанием успешна
 * @retval false если какой либо пин кнопки не инициализировался, как EXTI
 */
bool power_manager_init (void);

/** 
 * @brief Сбросить таймер активности
 * @details Функция должна вызываться: 
 *          - при любом событии нажатия кнопки
 *          - только из состояния ::Idle_Setting
 */
void power_manager_kick(void);

/** @brief Проверить условие бездействия и уйти в сон */
void power_manager_tick(void);

/** @brief Войти в режим сна прямо сейчас */
void power_manager_sleep_now(void);

/** @} */

#endif /* POWER_MANAGER_H_ */