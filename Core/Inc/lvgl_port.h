#ifndef LVGL_PORT_H
#define LVGL_PORT_H

#include "main.h"
#include "stm32f4xx_hal_def.h"
#include "lvgl.h"

HAL_StatusTypeDef LVGL_PORT_INIT(void);
lv_indev_t *LVGL_Port_Encoder_Init(void);

#endif 