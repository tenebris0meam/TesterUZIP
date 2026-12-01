#ifndef SCREEN_HARDWARE_FAIL_H_
#define SCREEN_HARDWARE_FAIL_H_

#include "input_events.h"
#include "screens.h"

/** @brief Запомнить причины аварии для показа. */
void screen_hardwarefail_on_enter (void);
/** @brief Вызывается при уходе с экрана «Аппаратная ошибка». */
void screen_hardwarefail_on_exit (void);
/** @brief Рисует экран «Аппаратная ошибка»; вызывается для каждой полосы кадра. */
void screen_hardwarefail_render (void);
/**
 * @brief Разбирает событие ввода на экране «Аппаратная ошибка». Enter подтверждает очередную причину; когда подтверждены все, поднимается ::EnterAccepted и открывается главный экран.
 * @return следующий экран; текущий, если переход не нужен
 */
ScreenID screen_hardwarefail_handle_event (InputEvent);

#endif /* SCREEN_HARDWARE_FAIL_H_ */