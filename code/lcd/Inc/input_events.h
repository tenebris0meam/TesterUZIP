#ifndef INPUT_EVENTS_H_
#define INPUT_EVENTS_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @addtogroup LCD_DISPLAY
 * @{
 */
/** @brief Событие ввода, разбираемое текущим экраном. */
typedef enum {
    InputEvent_HelloScreenTimeout,
    InputEvent_ButtonPressed_Previous, 
    InputEvent_ButtonPressed_Cancel, 
    InputEvent_ButtonTripplePressed_Cancel,
    InputEvent_ButtonPressed_Next, 
    InputEvent_ButtonPressed_Enter, 
    InputEvent_TestSequenceComplete,
    InputEvent_TestDeniedScreenTimeout,
    InputEvent_SystemEvent,
    InputEvent_HardwareFail,
    InputEvent_Count
} InputEvent;

/** @brief Сообщить, что прогон завершён: экран перейдёт на итоги. */
void inputevent_testing_completed (void);
/**
 * @brief Забрать ожидающее событие ввода и сбросить его.
 * @return событие или ::InputEvent_Count, если событий нет
 */
InputEvent inputevent_get_state (void);
/** @brief Сформировать событие ввода: завершение прогона, таймауты приветствия и отмены, кнопки (по фронту; тройное нажатие Cancel на экранах прогона). */
void inputevent_routine (void);
/** @brief Запустить показ приветствия (2 с). */
void inputevent_enable_init (void);
/** @brief Выдать экрану событие ::InputEvent_SystemEvent. */
void inputevent_enable_systemevent (void);
/**
 * @brief Выдать экрану событие ::InputEvent_HardwareFail.
 * @ingroup FAULT_HANDLING
 */
void inputevent_enable_hardwarefail (void);
/** @brief Запустить показ экрана отмены теста (2 с). */
void inputevent_enable_testdenied (void);

/** @} */
#endif /* INPUT_EVENTS_H_ */