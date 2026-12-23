/**
 * @file multipole_countdown.c
 * @brief Функции состояния ::MultiPoleCountdown
 */
 
#include "states/multipole_countdown.h"
#include "buzzer.h"
#include "commutator.h"
#include "display.h"
#include "input_events.h"
#include "multi_pole_test.h"
#include "proccessor.h"

/**
 * @addtogroup STATE_MULTIPOLE
 * @{
 */

void proccessor_multipole_countdown_on_enter (void) {
    multi_pole_test_start_countdown();
    return;
}

void proccessor_multipole_countdown_on_exit (void) {
    display_set_updatepolicy(DisplayUpdateSuspended);
    return;
}

void proccessor_multipole_countdown_process (void) {
    static uint8_t previous_sec = 0;
    uint8_t current_sec = multi_pole_test_countdown_remaining();
    if (current_sec != previous_sec) {
        previous_sec = current_sec;
        buzzer_turn_on();
        return;
    }
    if (!current_sec) {
        proccessor_raise_event(CountdownComplete);
        inputevent_enable_systemevent();
    }
    return;
}

State proccessor_multipole_countdown_handle_event (Event event) {
    switch (event) {
        case CountdownComplete: return Generation;

        /* Повторный ALERT уже не является ожидаемым подтверждением. */
        case AlertActive: 
            inputevent_enable_hardwarefail();
            return HardwareFail;

        case TestDeniedByUser: 
        case ReturnToIdle: 
            commutator_deny_commutation();
            return Idle_Setting;

        default: return MultiPoleCountdown;
    }
}

/** @} */