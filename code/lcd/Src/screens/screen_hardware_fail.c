/**
 * @file screen_hardware_fail.c
 * @brief Функции экрана ::ScreenHardwareFail
 */
 
#include "screens/screen_hardware_fail.h"
#include "fonts.h"
#include "framebuffer.h"
#include "proccessor.h"
#include "screens.h"
#include "strbuf.h"
#include "strings_def.h"

/**
 * @addtogroup SCREENS_SYSTEM
 * @{
 */

/** @brief Причины аварии, ещё не подтверждённые оператором. */
static TypeFail typefail_screen = NoFail;

/** @brief Показана ли хотя бы одна причина аварии. */
static bool error_seen = false;

void screen_hardwarefail_on_enter (void) {
    typefail_screen = typefail;
    return;
}

void screen_hardwarefail_on_exit (void) {
    typefail_screen = NoFail;
    return;
}

void screen_hardwarefail_render (void) {
    uint8_t x = workspace_start_x, y = workspace_start_y;
    StrBuf_TypeDef sb;
    strbuf_init(&sb, linebuffer, linebuffer_size);
    strbuf_str(&sb, HARDWAREFAIL_CYRILIC);
    fb_draw_string_centered_xy(workspace_start_x, 
                                workspace_width_in_px, 
                                y, 
                                strbuf_cstr(&sb));
    strbuf_clear(&sb);
    y += 2 * cgxyz.height_px;

    if (typefail_screen & OverCurrent) {
        strbuf_str(&sb, "QKHXJNL");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;

        strbuf_str(&sb, "ANK\\XNI");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;

        
        strbuf_str(&sb, "RNJ!");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;
        error_seen = true;
    } else if (typefail_screen & OverVoltage) {
        strbuf_str(&sb, "QKHXJNL");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;

        strbuf_str(&sb, "B[QNJNE");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;

        
        strbuf_str(&sb, "M@OP_FEMHE!");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;
        error_seen = true;
    } else if (typefail_screen & UnderCurrent) {
        strbuf_str(&sb, "NRPHV@REKM[I");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;

        strbuf_str(&sb, "RNJ!");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;
        error_seen = true;
    } else if (typefail_screen & UnderVoltage) {
        strbuf_str(&sb, "NRPHV@REKMNE");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;

        strbuf_str(&sb, "M@OP_FEMHE!");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;
        error_seen = true;
    } else if (typefail_screen & MathOverflow) {
        strbuf_str(&sb, "Onkswemn qkhxjnl");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;

        strbuf_str(&sb, "ank|xne gm`wemhe!");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;
        error_seen = true;
    } else if (typefail_screen & MemoryError) {
        strbuf_str(&sb, "Wrn-rn onxkn");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;

        strbuf_str(&sb, "me r`j!");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;
        error_seen = true;
    } else if (typefail_screen == NoFail && !error_seen) {
        strbuf_str(&sb, "Meopedbhdemm` nxhaj`");
        fb_draw_string_centered_xy(workspace_start_x, 
                                    workspace_width_in_px, 
                                    y, 
                                    strbuf_cstr(&sb));
        strbuf_clear(&sb);
        y += cgxyz.height_px;
    }

    return;
}

ScreenID screen_hardwarefail_handle_event (InputEvent event) {
    switch (event) {
        case InputEvent_ButtonPressed_Enter: 
            if (typefail_screen & OverCurrent) {
                typefail_screen &= (~OverCurrent);
            } else if (typefail_screen & OverVoltage) {
                typefail_screen &= (~OverVoltage);
            } else if (typefail_screen & UnderCurrent) {
                typefail_screen &= (~UnderCurrent);
            } else if (typefail_screen & UnderVoltage) {
                typefail_screen &= (~UnderVoltage);
            } else if (typefail_screen & MathOverflow) {
                typefail_screen &= (~MathOverflow);
            } else if (typefail_screen & MemoryError) {
                typefail_screen &= (~MemoryError);
            }
            if (typefail_screen == NoFail) {
                proccessor_raise_event(EnterAccepted);
                error_seen = false;
                return ScreenMain;
            } else {
                return ScreenHardwareFail;
            }
        default: return ScreenHardwareFail;
    }
}

/** @} */