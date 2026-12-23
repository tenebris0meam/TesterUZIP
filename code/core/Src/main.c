/**
 * @file main.h
 * @brief Функции модуля ядра
 */
#include "main.h"
#include <stdbool.h>

#include "pwr.h"
#include "stm32f1xx_ll_gpio.h"
#include "stm32f1xx_ll_bus.h"
#include "stm32f1xx_ll_system.h"
#include "stm32f1xx_ll_rcc.h"
#include "stm32f1xx_ll_utils.h"

#include "dma.h"
#include "gpio.h"
#include "spi.h"
#include "system_stm32f1xx.h"
#include "tim.h"
#include "delay.h"
#include "buzzer.h"

#include "calc.h"
#include "display.h"
#include "keyboard.h"
#include "ina239_user.h"
#include "configurator.h"
#include "proccessor.h"


/**
 * @addtogroup CORE
 * @{
 */

/** @brief Отключить JTAG, оставить SWD: освобождает PA15, PB3 и PB4. */
static void disable_JTAG (void) {
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_AFIO);
    LL_GPIO_AF_Remap_SWJ_NOJTAG();
    return;
}

/** 
 * @brief Настройка тактирования
 * @details HSE через PLL до 60 МГц, APB1 30 МГц, APB2 60 МГц, два такта ожидания Flash
 */
void SystemClock_Config (void) {
    LL_FLASH_SetLatency(LL_FLASH_LATENCY_2);
    while (LL_FLASH_GetLatency() != LL_FLASH_LATENCY_2) { }

    LL_RCC_HSE_Enable();
    while (LL_RCC_HSE_IsReady() != 1) { }
    
#if defined DEBUG
    // Кварц на 8 МГц, после PLL будет: (8/2) * 15 = 60 МГц
    LL_RCC_PLL_ConfigDomain_SYS(LL_RCC_PLLSOURCE_HSE_DIV_2, LL_RCC_PLL_MUL_15);
#else
    // Кварц на 25 МГц, после PLL будет: (25/1) * 2 = 50 МГц
    LL_RCC_PLL_ConfigDomain_SYS(LL_RCC_PLLSOURCE_HSE_DIV_1, LL_RCC_PLL_MUL_2);
#endif
    LL_RCC_PLL_Enable();
    while (LL_RCC_PLL_IsReady() != 1) { }

    // AHB шина равна SYSCLK
    LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);
    // APB1 шина равна SYSCLK/2
    LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_2);
    // APB2 шина равна SYSCLK
    LL_RCC_SetAPB2Prescaler(LL_RCC_APB2_DIV_1);
    LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_PLL);
    while (LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_PLL) { }

#if defined DEBUG
    LL_SetSystemCoreClock(60000000);
#else 
    LL_SetSystemCoreClock(50000000);
#endif
    LL_Init1msTick(SystemCoreClock);
    return;
}

/**
 * @brief Инициализация периферии: GPIO, TIM1, TIM2, TIM3, TIM4, SPI2, DMA1, PWR.
 * @retval false при первой ошибке
 * @retval true если вся периферия успешно инициализирована
 */
static bool Hardware_Init (void) {
    if (!GPIO_Init()) {
        return false;
    }
    
    if (!TIM1_Init()) {
        return false;
    }

    if (!TIM2_Init()) {
        return false;
    }

    if (!TIM3_Init()) {
        return false;
    }

    if (!TIM4_Init()) {
        return false;
    }

    if (!SPI2_Init()) {
        return false;
    }

    if (!DMA1_SPI2_Init()) {
        return false;
    }

    if (!power_manager_init()) {
        return false;
    }

    return true;
}

/**
 * @brief Инициализация программной части: конфигурация, INA239, дисплей, регулятор, клавиатура, автомат.
 * @retval false при первой ошибке
 * @retval true если все модули успешно инициализированы
 */
static bool Software_Init () {
    if (!configurator_read_config()) {
        return false;
    }

    if (!INA239_MainInit()) {
        return false;
    }

    if (!display_init()) {
        return false;
    }

    if (!calc_integrator_Init()) {
        return false;
    }

    keyboard_init();

    proccessor_init_state();

    return true;
}



#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wmain-return-type"
/** @brief Точка входа: тактирование, инициализация и главный цикл (события автомата, зуммер, дисплей). Не возвращается. */
__attribute__((noreturn)) void main (void) {
    disable_JTAG();
    SystemClock_Config();
    delay_init(SystemCoreClock);

    if (!Hardware_Init()) {
        Error_Handler();
    }

    if (!Software_Init()) {
        Error_Handler();
    }

    while (true) {
        State tester_state = proccessor_get_state();
        Event event = proccessor_take_event();
        if (event != Event_Count) {
            State new_state = proccessor[tester_state].handle_event(event);
            if (tester_state != new_state) {
                proccessor[tester_state].on_exit();
                proccessor_change_state(new_state);
                tester_state = new_state;
                proccessor[tester_state].on_enter();
            }
        }
        proccessor[tester_state].proccess();

        buzzer_routine();
        display_routine();
    }
}
#pragma clang diagnostic pop

__attribute__((noreturn)) void Error_Handler (void) {
    __disable_irq();
    while (true) {
        LL_GPIO_ResetOutputPin(BUZZER_GPIO_Port, BUZZER_GPIO_Pin);
        delay_ms(500);

        LL_GPIO_SetOutputPin(BUZZER_GPIO_Port, BUZZER_GPIO_Pin);
        delay_ms(500);
    }
}

/** @} */