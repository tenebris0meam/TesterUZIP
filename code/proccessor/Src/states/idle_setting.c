/**
 * @file idle_setting.c
 * @brief Функции состояния ::Idle_Setting
 */
 
#include "states/idle_setting.h"
#include "calc.h"
#include "keyboard.h"
#include "model.h"
#include "display.h"
#include "params.h"
#include "pwr.h"
#include "proccessor.h"
#include "resolver.h"
#include "ina239.h"
#include "ina239_user.h"
#include "tim.h"

/**
 * @addtogroup STATE_IDLE
 * @{
 */

void proccessor_idle_on_enter (void) {
    /* Restore the normal overcurrent threshold after leaving manual generation. */
    (void)INA239_WriteShuntOvervoltageLimit(INA239_GetInstance(), (int16_t)SOVL_MAX);
    (void)INA239_WriteShuntUndervoltageLimit(INA239_GetInstance(), (int16_t)SOVL_MIN);
    display_set_updatepolicy(DisplayUpdateEnable);
    TIM2_Start();
    return;
}

void proccessor_idle_on_exit (void) {
    TIM2_Stop();
    cnt_minutes = 0;
    /*
     * Выйти из Idle можно только на запуск прогона, поэтому результаты
     * прошлого прогона обнуляем здесь - и счётчики, и указатель на
     * очередную последовательность.
     */
    model_reset_results();
    calc_reset_sweep();
#ifdef TESTER_MODES
    resolver_set_new_mode(test_config.mode_id);
#endif 
    if (test_config.mode_id == CheckDevice) {
        uint8_t TVS_num = test_runtime.current_device->num_seqs_type0;
        uint8_t VAR_num = test_runtime.current_device->num_seqs_type1;
        uint8_t GDT_num = test_runtime.current_device->num_seqs_type2;
        if (TVS_num) {
            resolver_set_TVS_VAR();
        } else if (VAR_num) {
            resolver_set_TVS_VAR();
        } else if (GDT_num) {
            resolver_set_GDT();
        }
        if (!model_alloc_test_results(TVS_num + VAR_num + GDT_num)) {
            proccessor_raise_event(ReturnToIdle);
        }
    }
    return;
}

void proccessor_idle_proccess (void) {
    if (keyboard_is_button_pressed()) {
        power_manager_kick();
    }
    power_manager_tick();
    return;
}

State proccessor_idle_handle_event (Event event) {
    switch (event) {
        case TestConfirmedByUser: return Commutation;
        case ReturnToIdle: return Idle_Setting;
        case AlertActive: 
            inputevent_enable_hardwarefail();
            return HardwareFail;
        default: return Idle_Setting;
    }
}

/** @} */