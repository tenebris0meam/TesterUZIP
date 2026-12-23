/**
 * @file screen_multipole_wait.c
 * @brief Функции экрана ::ScreenMultiPoleWait
 */
 
#include "screens/screen_multipole_wait.h"
#include "framebuffer.h"
#include "fonts.h"
#include "input_events.h"
#include "model.h"
#include "multi_pole_test.h"
#include "screens.h"
#include "strbuf.h"
#include "proccessor.h"
#include "strings_def.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

void screen_multipole_wait_on_enter(void) {
    return;
}

void screen_multipole_wait_on_exit(void) {
    return;
}

void screen_multipole_wait_render (void) {
    StrBuf_TypeDef sb;
    strbuf_init(&sb, linebuffer, linebuffer_size);

    uint8_t cur_x;
    uint8_t cur_y = workspace_start_y;

    strbuf_str(&sb, TO_TEST_CYRILIC);
    fb_draw_string_centered_xy(workspace_start_x, 
                                workspace_width_in_px, 
                                cur_y, 
                                strbuf_cstr(&sb));
    cur_y += cgxyz.height_px;

    strbuf_clear(&sb);
    screen_append_device_name(&sb);
    fb_draw_string_centered_xy(workspace_start_x, 
                                workspace_width_in_px, 
                                cur_y, 
                                strbuf_cstr(&sb));
    cur_y += 2 * cgxyz.height_px;
    // пропускаем 2 строки для красоты

    strbuf_clear(&sb);
    strbuf_str(&sb, "Sqr`mnbhre ");
    strbuf_str(&sb, PROBEBLACK_CYRILIC);
    strbuf_str(&sb, " m` ");
    strbuf_u32(&sb, (uint32_t)test_runtime.current_sequence->output_pin + 1U, 0);
    fb_draw_string_centered_xy(workspace_start_x,
                                workspace_width_in_px,
                                cur_y,
                                strbuf_cstr(&sb));
    cur_y += cgxyz.height_px;

    strbuf_clear(&sb);
    strbuf_str(&sb, "G`ljmhre ");
    strbuf_str(&sb, PROBERED_CYRILIC);
    strbuf_str(&sb, " m` ");
    strbuf_str(&sb, PROBEBLACK_CYRILIC);
    fb_draw_string_centered_xy(workspace_start_x, 
                               workspace_width_in_px, 
                               cur_y, 
                               strbuf_cstr(&sb));
    cur_y += cgxyz.height_px;

    strbuf_clear(&sb);
    strbuf_str(&sb, "S B`q asder ");
    strbuf_u32(&sb, MULTI_POLE_TEST_COUNTDOWN_SECONDS, 0);
    strbuf_str(&sb, " qej m` ");
    fb_draw_string_centered_xy(workspace_start_x, 
                               workspace_width_in_px, 
                               cur_y, 
                               strbuf_cstr(&sb));
    cur_y += cgxyz.height_px;

    strbuf_clear(&sb);
    strbuf_str(&sb, "sqr`mnbjs ");
    strbuf_str(&sb, PROBERED_CYRILIC);
    strbuf_str(&sb, " m` ");
    strbuf_u32(&sb, (uint32_t)test_runtime.current_sequence->input_pin + 1U, 0);
    fb_draw_string_centered_xy(workspace_start_x, 
                               workspace_width_in_px, 
                               cur_y, 
                               strbuf_cstr(&sb));
    return;
}

ScreenID screen_multipole_wait_handle_event (InputEvent event) {
    switch (event) {
        case InputEvent_ButtonTripplePressed_Cancel:
            proccessor_raise_event(TestDeniedByUser);
            return ScreenTestDenied;
        case InputEvent_SystemEvent: return ScreenMultiPoleCountdown;
        case InputEvent_HardwareFail: return ScreenHardwareFail;
        default: return ScreenMultiPoleWait;
    }
}

/** @} */