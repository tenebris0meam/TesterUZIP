/**
 * @file delay.h
 * @brief Заголовочный файл функций управления задержками
 */
#ifndef DELAY_H_
#define DELAY_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup CORE_DELAY Задержки и таймауты
 * @brief Неблокирующий отсчёт времени по `DWT->CYCCNT` и блокирующие задержки.
 * @ingroup CORE
 */
 
/**
 * @addtogroup CORE_DELAY
 * @{
 */

/** @brief Единицы времени задержки. */
typedef enum {
    Millis, /**< Миллисекунды */
    Micros  /**< Микросекунды */
} DelayTimeType;

/**
 * @brief Включить счётчик тактов `DWT->CYCCNT`, рассчитать коэффициенты пересчёта и освободить все задачи.
 * @param SystemCoreClock_Hz частота ядра, Гц
 */
void delay_init (uint32_t SystemCoreClock_Hz);

/**
 * @brief Зарегистрировать задачу отсчёта времени.
 * @param[out] task_id  номер задачи
 * @param delay длительность
 * @param type_delay единицы: мс или мкс @ref DelayTimeType
 * @retval false если длительность не помещается в 32 бита тактов или нет свободной задачи
 * @retval true если регистрация успешна
 * @note Всего единовременно может быть активно 32 задачи отсчёта времени
 */
bool delay_register_task (uint8_t *task_id, uint32_t delay, DelayTimeType type_delay);

/**
 * @brief Перезапустить отсчёт задачи с текущего момента.
 * @param task_id номер задачи
 */
void delay_update_task (uint8_t task_id);

/**
 * @brief Освободить задачу.
 * @param task_id номер задачи
 */
void delay_unregister_task (uint8_t task_id);

/**
 * @brief Проверить, не вышло ли время. По истечении задача освобождается.
 * @param task_id номер задачи
 * @retval true, пока время не вышло
 * @retval false, если время вышло
 * @note Если функция вернула false, то задача помечается, как просроченный
 *       и становится недоступна для обновления
 */
bool delay_is_not_yet_expired (uint8_t task_id);

/**
 * @brief Блокирующая задержка. Если свободной задачи нет или время слишком велико, возвращается сразу.
 * @param ms миллисекунды
 */
void delay_ms (uint32_t ms);

/**
 * @brief Блокирующая задержка. Если свободной задачи нет или время слишком велико, возвращается сразу.
 * @param us микросекунды
 */
void delay_us (uint32_t us);

/** @} */

#endif /* DELAY_H_ */