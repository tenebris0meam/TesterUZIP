/**
 * @file screen_multipole_countdown.c
 * @brief Функции экрана ::ScreenMultiPoleCountdown
 */
 
#include "screens/screen_multipole_countdown.h"
#include "framebuffer.h"
#include "fonts.h"
#include "input_events.h"
#include "screens.h"
#include "strbuf.h"
#include "multi_pole_test.h"
#include "proccessor.h"
#include "strings_def.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */

void screen_multipole_countdown_on_enter(void) {
    return;
}

void screen_multipole_countdown_on_exit(void) {
    return;
}

void screen_multipole_countdown_render (void) {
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
    strbuf_str(&sb, "Qr`pr wepeg: ");
    strbuf_u32(&sb, multi_pole_test_countdown_remaining(), 0);
    fb_draw_string_centered_xy(workspace_start_x,
                                workspace_width_in_px,
                                cur_y,
                                strbuf_cstr(&sb));
    return;
}

ScreenID screen_multipole_countdown_handle_event (InputEvent event) {
    switch (event) {
        case InputEvent_ButtonTripplePressed_Cancel:
            proccessor_raise_event(TestDeniedByUser);
            return ScreenTestDenied;
        case InputEvent_SystemEvent: return ScreenTestRunning;
        case InputEvent_HardwareFail: return ScreenHardwareFail;
        default: return ScreenMultiPoleCountdown;
    }
}

/** @} */