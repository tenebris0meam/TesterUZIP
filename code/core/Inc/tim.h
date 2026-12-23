/**
 * @file tim.h
 * @brief Заголовочный файл функций управления аппаратными таймерами
 */
#ifndef TIM_H
#define TIM_H

#include <stdbool.h>
#include <stdint.h>
 
/**
 * @defgroup CORE_TIM Таймеры
 * @brief TIM1 - ШИМ генератора и Break, TIM2 - таймер активности, TIM3 - опрос INA239, TIM4 - опрос клавиатуры.
 * @ingroup CORE
 */

/**
 * @addtogroup CORE_TIM
 * @{
 */

/**
 * @brief Настроить TIM1
 * @details ШИМ 50 кГц на PA8 (канал 1) и вход аварийной остановки BKIN на PB12 (ALERT INA239). 
 *          Выход остаётся отключённым и в низком уровне до TIM1_Start_PWM().
 * @return false при ошибке инициализации
 * @mermaidfile tim1_init.mmd "Блок-схема инициализации TIM1"
 */
bool TIM1_Init (void);

/** @brief Разрешить прерывание Break и включить выходы TIM1. */
void TIM1_Start_PWM (void);

/** @brief Запретить прерывание Break и отключить выходы TIM1 (безопасный уровень - низкий). */
void TIM1_Stop_PWM (void);

/**
 * @brief Записать значение сравнения канала 1; скважность = CCR / ARR
 * @param CCR_val значение сравнения
 */
void TIM1_set_CCR_value (uint32_t CCR_val);

/**
 * @brief Частота счёта TIM1.
 * @return частота, Гц
 */
uint32_t TIM1_get_clock_frequency (void);

/**
 * @brief Текущая частота ШИМ.
 * @return частота, Гц
 */
uint32_t TIM1_get_PWM_frequency (void);

/**
 * @brief Изменить частоту ШИМ, пересчитав CCR1 пропорционально.
 * @param new_PWM_freq частота, Гц (1000...200000)
 * @return false, если частота вне диапазона или ARR не помещается
 */
bool TIM1_set_PWM_frequency (uint32_t new_PWM_freq);

/**
 * @brief Настроить TIM3 (счёт 1 МГц) как источник периодических запросов к INA239. Счёт не запускается.
 * @return false при ошибке инициализации
 * @mermaidfile tim_basic_init.mmd "Блок-схема инициализации TIM3"
 */
bool TIM3_Init (void);

/** @brief Включить прерывание и счёт TIM3. */
void TIM3_Start_Count (void);

/** @brief Выключить прерывание и счёт TIM3. */
void TIM3_Stop_Count (void);

/**
 * @brief Задать период обновления TIM3.
 * @param new_update_time_us период, мкс
 */
void TIM3_Change_Update_Time (uint32_t new_update_time_us);

/**
 * @brief Настроить TIM4 как таймер опроса клавиатуры с периодом ::POLL_PERIOD_MS. Счёт не запускается.
 * @return false при ошибке инициализации
 * @mermaidfile tim_basic_init.mmd "Блок-схема инициализации TIM4"
 */
bool TIM4_Init (void);

/** @brief Включить прерывание и счёт TIM4. */
void TIM4_Start (void);

/** @brief Выключить прерывание и счёт TIM4. */
void TIM4_Stop (void);

/**
 * @brief Настроить TIM2 как таймер активности с периодом 1 минута. Счёт не запускается.
 * @return false при ошибке инициализации
 * @mermaidfile tim_basic_init.mmd "Блок-схема инициализации TIM2"
 */
bool TIM2_Init (void);

/** @brief Включить прерывание и счёт TIM2. */
void TIM2_Start (void);

/** @brief Выключить прерывание и счёт TIM2. */
void TIM2_Stop (void);

/** @} */

#endif /* TIM_H */