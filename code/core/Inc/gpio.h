#ifndef GPIO_H
#define GPIO_H

#include <stdbool.h>
#include <stdint.h>
#include "stm32f103xb.h"
#include "stm32f1xx_ll_exti.h"
#include "stm32f1xx_ll_gpio.h"

/**
 * @brief Настроить порты A и B: кнопки, мультиплексоры, реле, дисплей, зуммер. Выходы приводятся в выключенное состояние.
 * @return false при ошибке инициализации порта
 */
bool GPIO_Init (void);

/** @brief Вывод микроконтроллера: порт и маска пина. */
typedef struct {
    GPIO_TypeDef *port;  /**< Порт GPIO */
    uint32_t pin;  /**< Маска пина (LL_GPIO_PIN_x) */
} Pin_TypeDef;

extern const Pin_TypeDef BUZZER;
extern const Pin_TypeDef nCS_MON;
extern const Pin_TypeDef nALERT;
extern const Pin_TypeDef nCS_LCD;
extern const Pin_TypeDef LCD_ADDR0;
extern const Pin_TypeDef nRESET_LCD;
extern const Pin_TypeDef HV_GEN_PWM;
extern const Pin_TypeDef nMUX1_EN;
extern const Pin_TypeDef MUX1_A;
extern const Pin_TypeDef MUX1_B;
extern const Pin_TypeDef MUX1_C;
extern const Pin_TypeDef nMUX2_EN;
extern const Pin_TypeDef MUX2_A;
extern const Pin_TypeDef MUX2_B;
extern const Pin_TypeDef MUX2_C;
extern const Pin_TypeDef PROBE_EN;
extern const Pin_TypeDef DSUB_EN;
extern const Pin_TypeDef RJ_SHIELD_P;
extern const Pin_TypeDef RJ_SHIELD_N;

extern const Pin_TypeDef BUTTON_UP;
extern const Pin_TypeDef BUTTON_DOWN;
extern const Pin_TypeDef BUTTON_REJECT;
extern const Pin_TypeDef BUTTON_ACCEPT;



/**
 * @brief Установить уровень на выводе.
 * @param pin вывод
 * @param state true - высокий уровень
 */
static inline void Pin_Set_State (const Pin_TypeDef *pin, bool state) {
    return (state ? 
            LL_GPIO_SetOutputPin(pin->port, pin->pin) : 
            LL_GPIO_ResetOutputPin(pin->port, pin->pin));
}

/**
 * @brief Прочитать уровень на выводе.
 * @param pin вывод
 * @return true при высоком уровне
 */
static inline bool Pin_Get_State (const Pin_TypeDef *pin) {
    return (bool)LL_GPIO_IsInputPinSet(pin->port, pin->pin);
}

/** 
 * @brief Перевести @ref GPIO_LL_EC_PIN в @ref GPIO_LL_EC_EXTI_LINE
 * @details При передаче значения, не являющегося @ref GPIO_LL_EC_PIN,
 *          функция вернёт UINT32_MAX
 * @param gpio_pin @ref GPIO_LL_EC_PIN
 * @return @ref GPIO_LL_EC_EXTI_LINE
 */
static inline uint32_t Pin_Trans_Line (uint32_t gpio_pin) {
    switch (gpio_pin) {
        case LL_GPIO_PIN_0: return LL_GPIO_AF_EXTI_LINE0;
        case LL_GPIO_PIN_1: return LL_GPIO_AF_EXTI_LINE1;
        case LL_GPIO_PIN_2: return LL_GPIO_AF_EXTI_LINE2;
        case LL_GPIO_PIN_3: return LL_GPIO_AF_EXTI_LINE3;
        case LL_GPIO_PIN_4: return LL_GPIO_AF_EXTI_LINE4;
        case LL_GPIO_PIN_5: return LL_GPIO_AF_EXTI_LINE5;
        case LL_GPIO_PIN_6: return LL_GPIO_AF_EXTI_LINE6;
        case LL_GPIO_PIN_7: return LL_GPIO_AF_EXTI_LINE7;
        case LL_GPIO_PIN_8: return LL_GPIO_AF_EXTI_LINE8;
        case LL_GPIO_PIN_9: return LL_GPIO_AF_EXTI_LINE9;
        case LL_GPIO_PIN_10: return LL_GPIO_AF_EXTI_LINE10;
        case LL_GPIO_PIN_11: return LL_GPIO_AF_EXTI_LINE11;
        case LL_GPIO_PIN_12: return LL_GPIO_AF_EXTI_LINE12;
        case LL_GPIO_PIN_13: return LL_GPIO_AF_EXTI_LINE13;
        case LL_GPIO_PIN_14: return LL_GPIO_AF_EXTI_LINE14;
        case LL_GPIO_PIN_15: return LL_GPIO_AF_EXTI_LINE15;
        default: return UINT32_MAX;
    }
}

/** 
 * @brief Перевести @ref GPIO_LL_EC_PIN в @ref EXTI_LL_EC_LINE
 * @details При передаче значения, не являющегося @ref GPIO_LL_EC_PIN,
 *          функция вернёт UINT32_MAX
 * @param gpio_pin @ref GPIO_LL_EC_PIN
 * @return @ref EXTI_LL_EC_LINE
 */
static inline uint32_t Pin_Trans_EXTI (uint32_t gpio_pin) {
    switch (gpio_pin) {
        case LL_GPIO_PIN_0: return LL_EXTI_LINE_0;
        case LL_GPIO_PIN_1: return LL_EXTI_LINE_1;
        case LL_GPIO_PIN_2: return LL_EXTI_LINE_2;
        case LL_GPIO_PIN_3: return LL_EXTI_LINE_3;
        case LL_GPIO_PIN_4: return LL_EXTI_LINE_4;
        case LL_GPIO_PIN_5: return LL_EXTI_LINE_5;
        case LL_GPIO_PIN_6: return LL_EXTI_LINE_6;
        case LL_GPIO_PIN_7: return LL_EXTI_LINE_7;
        case LL_GPIO_PIN_8: return LL_EXTI_LINE_8;
        case LL_GPIO_PIN_9: return LL_EXTI_LINE_9;
        case LL_GPIO_PIN_10: return LL_EXTI_LINE_10;
        case LL_GPIO_PIN_11: return LL_EXTI_LINE_11;
        case LL_GPIO_PIN_12: return LL_EXTI_LINE_12;
        case LL_GPIO_PIN_13: return LL_EXTI_LINE_13;
        case LL_GPIO_PIN_14: return LL_EXTI_LINE_14;
        case LL_GPIO_PIN_15: return LL_EXTI_LINE_15;
        default: return UINT32_MAX;
    }
}

#endif /* GPIO_H */