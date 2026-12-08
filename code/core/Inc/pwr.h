#ifndef POWER_MANAGER_H_
#define POWER_MANAGER_H_

#include <stdbool.h>
#include <stdint.h>

/** Время простоя до ухода в сон, минут */
#define SLEEP_TIME_MIN (3U)

extern volatile uint8_t cnt_minutes;

/** Инициализация: настройка EXTI для кнопок, сброс таймера активности */
bool power_manager_init (void);

/** Сбросить таймер активности (вызывать при любом событии) */
void power_manager_kick(void);

/** Вызывать в главном цикле – проверяет таймер и при необходимости уходит в сон */
void power_manager_tick(void);

/** Принудительный вход в сон (например, по команде) */
void power_manager_sleep_now(void);

#endif /* POWER_MANAGER_H_ */