/**
 * @file input_events.h
 * @brief Заголовочный файл событий ввода
 */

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
    InputEvent_HelloScreenTimeout, /**< Вышло время показа экрана приветствия */
    InputEvent_ButtonPressed_Previous, /**< Была нажата кнопка "Вверх" */
    InputEvent_ButtonPressed_Cancel, /**< Была нажата кнопка "Назад" */
    InputEvent_ButtonTripplePressed_Cancel, /**< Была трижды нажата кнопка "Назад" */
    InputEvent_ButtonPressed_Next, /**< Была нажата кнопка "Вниз" */
    InputEvent_ButtonPressed_Enter, /**< Была нажата кнопка "Ввод" */
    InputEvent_TestSequenceComplete, /**< Тестовая последовательность завершена */
    InputEvent_TestDeniedScreenTimeout, /**< Вышло время показа экрана отмены теста оператором */
    
    /**
     * @brief Системное событие
     * @details Используется в качестве сигнала дисплею, что нужно сменить экран
     *          Применяется:  
     *          1. в состоянии ::Generation, 
     *             когда у устройства Param_Device_TypeDef::connector_id == ::Probe в случае, 
     *             когда нужно уведомить дисплей о том, что тест завершён
     *          2. в состоянии ::MultiPoleWaitAlert, 
     *             когда необходимо уведомить дисплей о том, что замыкание щупов случилось
     *          3. в состоянии ::MultiPoleCountdown, 
     *             когда необходимо уведомить дисплей о том, что обратный отсчёт закончился
     */
    InputEvent_SystemEvent, 
    InputEvent_HardwareFail, /**< Был активирован ALERT */
    InputEvent_Count /**< Служебное значение: количество событий ввода */
} InputEvent;

/** @brief Сообщить, что прогон завершён: экран перейдёт на итоги. */
void inputevent_testing_completed (void);

/**
 * @brief Забрать ожидающее событие ввода и сбросить его.
 * @return InputEvent Событие ввода, ждущее разбора
 * @retval ::InputEvent_Count если ожидающих событий ввода нет
 */
InputEvent inputevent_get_state (void);

/** @brief Сформировать событие ввода: 
 *         - завершение прогона; 
 *         - таймауты приветствия и отмены
 *         - кнопки по фронту; 
 *         - тройное нажатие Cancel на экранах прогона
 */
void inputevent_routine (void);

/** @brief Запустить показ приветствия */
void inputevent_enable_init (void);

/** @brief Выдать экрану событие ::InputEvent_SystemEvent. */
void inputevent_enable_systemevent (void);

/**
 * @brief Выдать экрану событие ::InputEvent_HardwareFail.
 * @ingroup FAULT_HANDLING
 */
void inputevent_enable_hardwarefail (void);

/** @brief Запустить показ экрана отмены теста */
void inputevent_enable_testdenied (void);

/** @} */

#endif /* INPUT_EVENTS_H_ */