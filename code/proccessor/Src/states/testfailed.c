/**
 * @file testfailed.c
 * @brief Функции состояния ::TestFailed
 */

#include "states/testfailed.h"
#include "model.h"
#include "input_events.h"

/**
 * @addtogroup STATE_RESULT
 * @{
 */

void proccessor_testfailed_on_enter (void) {
    model_handle_test_result();
    return;
}

void proccessor_testfailed_on_exit (void) {
    return;
}

void proccessor_testfailed_proccess (void) {
    proccessor_raise_after_result();
    return;
}

State proccessor_testfailed_handle_event (Event event) {
    switch (event) {
        case TestResultRecorded: return Commutation;
        case TestSequenceFinished: return TestSequenceComplete;
        case AlertActive: 
            inputevent_enable_hardwarefail();
            return HardwareFail;
        case TestDeniedByUser: return Idle_Setting;
        default: return TestFailed;
    }
}

/** @} */