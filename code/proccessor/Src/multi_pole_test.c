/**
 * @file multi_pole_test.c
 * @brief Функции многополюсного теста
 */
 
#include "multi_pole_test.h"
#include "params.h"
#include "stm32f103xb.h"
#include "system_stm32f1xx.h"

/**
 * @addtogroup STATE_MULTIPOLE
 * @{
 */

/** @brief `DWT->CYCCNT` начала отсчёта. */
static uint32_t countdown_started_cycles;

/** @brief Запущен ли отсчёт. */
static bool countdown_started;

void multi_pole_test_start_countdown (void) {
    countdown_started_cycles = DWT->CYCCNT;
    countdown_started = true;
    return;
}

uint8_t multi_pole_test_countdown_remaining (void) {
    if (!countdown_started) {
        return 0U;
    }

    const uint32_t elapsed_cycles = DWT->CYCCNT - countdown_started_cycles;
    const uint32_t elapsed_seconds = elapsed_cycles / SystemCoreClock;

    if (elapsed_seconds >= MULTI_POLE_TEST_COUNTDOWN_SECONDS) {
        return 0U;
    }

    return (uint8_t)(MULTI_POLE_TEST_COUNTDOWN_SECONDS - elapsed_seconds);
}

bool multi_pole_test_countdown_finished (void) {
    return countdown_started && (multi_pole_test_countdown_remaining() == 0U);
}

bool multi_pole_test_is_device_needs_multipole (const Params_Device_TypeDef *dev) {
    return ((dev->connector_id == Probe) && 
            ((dev->num_seqs_type0 + dev->num_seqs_type1 + dev->num_seqs_type2) > 1));
}

/** @} */