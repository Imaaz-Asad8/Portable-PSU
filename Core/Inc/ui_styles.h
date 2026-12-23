#ifndef UI_STYLES_H
#define UI_STYLES_H

#include "lvgl.h"

#define UI_COLOR_BG 0x101820
#define UI_COLOR_SURFACE 0x172234
#define UI_COLOR_FOCUSED 0x163B42
#define UI_COLOR_ACCENT 0x38BDF8
#define UI_COLOR_TEXT 0xF8FAFC
#define UI_COLOR_MUTED 0x94A3B8
#define UI_COLOR_BORDER 0x29384B
#define UI_COLOR_SUCCESS 0x4ADE80
#define UI_COLOR_ERROR 0xF87171
#define UI_COLOR_VOLTAGE  0x38BDF8
#define UI_COLOR_CURRENT  0xFBBF24
#define UI_COLOR_POWER    0xC084FC

void ui_styles_init();

void ui_styles_apply_button(lv_obj_t *button);
void ui_styles_apply_screen(lv_obj_t *screen);
void ui_styles_apply_grid(lv_obj_t *grid);

#endif