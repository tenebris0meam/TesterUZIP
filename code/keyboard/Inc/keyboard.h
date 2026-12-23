/**
 * @file keyboard.h
 * @brief Модуль клавиатуры
 */

#ifndef KEYBOARD_H_
#define KEYBOARD_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup KEYBOARD Клавиатура
 * @brief Опрос четырёх кнопок с антидребезгом.
 * @see @ref keyboard
 */

/**
 * @addtogroup KEYBOARD
 * @{
 */

#define POLL_PERIOD_MS 10  ///< Период опроса клавиатуры, мс.

/** @brief Логические имена кнопок. */
typedef enum {
    Previous, /**< Кнопка "Вверх" */
    Cancel, /**< Кнопка "Назад" */
    Next, /**< Кнопка "Вниз" */
    Enter, /**< Кнопка "Ввод" */
    Button_Count /**< Служебное значение: количество кнопок */
} Keyboard_ButtonNames;

/** @brief Нажатая кнопка. */
typedef enum {
    NoActive, /**< Активной кнопки нет */
    PreviousActive, /**< Активна кнопка "Вверх" */
    CancelActive, /**< Активна кнопка "Назад" */
    NextActive, /**< Активна кнопка "Вниз" */
    EnterActive /**< Активна кнопка "Ввод" */
} Keyboard_ActiveButton;

/** @brief Сбросить состояние кнопок и запустить TIM4. */
void keyboard_init (void);

/** 
 * @brief Опрос кнопок с антидребезгом
 * @note Вызывается из TIM4_IRQHandler каждые ::POLL_PERIOD_MS
 */
void keyboard_routine (void);

/**
 * @brief Кнопка последнего подтверждённого нажатия.
 * @return Keyboard_ActiveButton активная кнопка после антидребезга
 */
Keyboard_ActiveButton keyboard_get_active_button (void);

/**
 * @brief Есть ли свежее нажатие. Признак держится до конца паузы после нажатия.
 * @retval false если не было нажатий
 * @retval true пока нажатие не отработано
 */
bool keyboard_is_button_pressed (void);

/** @} */

#endif /* KEYBOARD_H_ */