/**
 * @file testpassed.c
 * @brief Функции состояния ::TestPassed
 */
 
#include "states/testpassed.h"
#include "model.h"
#include "input_events.h"

/**
 * @addtogroup STATE_RESULT
 * @{
 */

void proccessor_testpassed_on_enter (void) {
    model_handle_test_result();
    return;
}

void proccessor_testpassed_on_exit (void) {
    return;
}

void proccessor_testpassed_proccess (void) {
    proccessor_raise_after_result();
    return;
}

State proccessor_testpassed_handle_event (Event event) {
    switch (event) {
        case TestResultRecorded: return Commutation;
        case TestSequenceFinished: return TestSequenceComplete;
        case AlertActive: 
            inputevent_enable_hardwarefail();
            return HardwareFail;
        case TestDeniedByUser: return Idle_Setting;
        default: return TestPassed;
    }
}

/** @} */