#ifndef UI_H
#define UI_H

#include "lvgl.h"

void UI_Init(lv_indev_t *encoder);
void UI_UpdateMeasurements(uint32_t voltage_mv, uint32_t current_ma);

#endif