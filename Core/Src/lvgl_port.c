#include "lvgl_port.h"
#include "encoder.h"
#include "lvgl.h"
#include "main.h"
#include "st7789.h"
#include "stm32f4xx_hal_def.h"
#include <src/indev/lv_indev.h>
#include <src/misc/lv_types.h>
#include <stdint.h>

#define LCD_WIDTH 320
#define LCD_HEIGHT 240
#define BUFFER 24

_Alignas(4) static uint16_t draw_buffer[BUFFER * LCD_WIDTH];

static void Display_Flush(lv_display_t *display, const lv_area_t *area,
                          uint8_t *px_map) {

  uint16_t width = area->x2 - area->x1 + 1;
  uint16_t height = area->y2 - area->y1 + 1;

  HAL_StatusTypeDef status = ST7789_WriteImageRGB565(
      area->x1, area->y1, width, height, (const uint16_t *)px_map);

  lv_display_flush_ready(display);

  if (status != HAL_OK) {
    Error_Handler();
  }
}

HAL_StatusTypeDef LVGL_PORT_INIT(void) {

  HAL_StatusTypeDef status = ST7789_Init();

  if (status != HAL_OK) {
    return status;
  }

  lv_display_t *display = lv_display_create(LCD_WIDTH, LCD_HEIGHT);

  if (display == NULL) {
    return HAL_ERROR;
  }

  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);

  lv_display_set_buffers(display, draw_buffer, NULL, sizeof(draw_buffer),
                         LV_DISPLAY_RENDER_MODE_PARTIAL);

  lv_display_set_flush_cb(display, Display_Flush);

  return HAL_OK;
}

static void Encoder_Read(lv_indev_t *indev, lv_indev_data_t *data) {

  data->enc_diff = Encoder_Delta();

  if (Encoder_Pressed()) {
    data->state = LV_INDEV_STATE_PRESSED;
  } else {
    data->state = LV_INDEV_STATE_RELEASED;
  }
}

lv_indev_t *LVGL_Port_Encoder_Init(void) {

  lv_indev_t *encoder = lv_indev_create();

  if (encoder == NULL) {
    return NULL;
  }

  lv_indev_set_type(encoder, LV_INDEV_TYPE_ENCODER);

  lv_indev_set_read_cb(encoder, Encoder_Read);

  return encoder;

}