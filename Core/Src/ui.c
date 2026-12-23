#include "ui.h"

#include "ui_common.h"
#include "ui_styles.h"
#include <stdint.h>

static lv_group_t *main_group;

static lv_obj_t *voltage_label;
static lv_obj_t *current_label;
static lv_obj_t *power_label;

static const int32_t main_columns[] = {LV_GRID_FR(1), LV_GRID_FR(1),
                                       LV_GRID_TEMPLATE_LAST};

static const int32_t main_rows[] = {24, LV_GRID_FR(1), 36, 56,
                                    LV_GRID_TEMPLATE_LAST};

static lv_obj_t *Add_Measurement(lv_obj_t *parent, const char *name,
                                 const char *value, uint32_t color,
                                 lv_obj_t **label_out) {

  lv_obj_t *container = lv_obj_create(parent);

  lv_obj_remove_style_all(container);
  lv_obj_remove_flag(container, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t *name_label = lv_label_create(container);
  lv_label_set_text(name_label, name);

  lv_obj_set_style_text_color(name_label, lv_color_hex(UI_COLOR_TEXT), 0);

  lv_obj_align(name_label, LV_ALIGN_TOP_MID, 0, 4);

  lv_obj_t *value_label = lv_label_create(container);

  lv_obj_set_style_text_font(value_label, &lv_font_montserrat_28, 0);

  lv_label_set_text(value_label, value);
  lv_obj_set_style_text_color(value_label, lv_color_hex(color), 0);
  lv_obj_center(value_label);

  *label_out = value_label;

  return container;
}

static lv_obj_t *Add_Power(lv_obj_t *parent, const char *value,
                           lv_obj_t **label_out) {

  lv_obj_t *container = lv_obj_create(parent);

  lv_obj_remove_style_all(container);
  lv_obj_remove_flag(container, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t *name_label = lv_label_create(container);
  lv_label_set_text(name_label, "OUTPUT POWER");
  lv_obj_set_style_text_color(name_label, lv_color_hex(UI_COLOR_TEXT), 0);

  lv_obj_align(name_label, LV_ALIGN_LEFT_MID, 4, 0);

  lv_obj_t *value_label = lv_label_create(container);
  lv_label_set_text(value_label, value);

  lv_obj_set_style_text_color(value_label, lv_color_hex(UI_COLOR_POWER), 0);

  lv_obj_set_style_text_font(value_label, &lv_font_montserrat_28, 0);

  lv_obj_align(value_label, LV_ALIGN_RIGHT_MID, -4, 0);

  *label_out = value_label;

  return container;
}

void UI_Init(lv_indev_t *encoder) {

  ui_styles_init();

  lv_obj_t *screen = lv_screen_active();
  ui_styles_apply_screen(screen);

  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

  main_group = lv_group_create();
  lv_indev_set_group(encoder, main_group);

  lv_obj_t *grid = ui_create_grid(screen, main_columns, main_rows);

  lv_obj_t *header = lv_label_create(grid);
  lv_label_set_text(header, "Portable PSU");
  lv_obj_set_style_text_align(header, LV_TEXT_ALIGN_CENTER, 0);
  ui_grid_place(header, 0, 0, 2, 1);
  lv_obj_set_style_text_color(header, lv_color_hex(UI_COLOR_TEXT), 0);

  lv_obj_t *voltage_btn =
      ui_create_button(grid, "Set Voltage", main_group, NULL);
  ui_grid_place(voltage_btn, 0, 3, 1, 1);

  lv_obj_set_style_text_color(voltage_btn, lv_color_hex(UI_COLOR_VOLTAGE),
                              LV_PART_MAIN);

  lv_obj_t *current_btn =
      ui_create_button(grid, "Set Current", main_group, NULL);
  ui_grid_place(current_btn, 1, 3, 1, 1);

  lv_obj_set_style_text_color(current_btn, lv_color_hex(UI_COLOR_CURRENT),
                              LV_PART_MAIN);

  lv_obj_t *voltage = Add_Measurement(grid, "VOLTAGE", "12.00 V",
                                      UI_COLOR_VOLTAGE, &voltage_label);
  ui_grid_place(voltage, 0, 1, 1, 1);

  lv_obj_t *current = Add_Measurement(grid, "CURRENT", "1.250 A",
                                      UI_COLOR_CURRENT, &current_label);
  ui_grid_place(current, 1, 1, 1, 1);

  lv_obj_t *power = Add_Power(grid, "15.00 W", &power_label);
  ui_grid_place(power, 0, 2, 2, 1);
  lv_obj_set_style_translate_y(power, -8, 0);

    UI_UpdateMeasurements(12000, 1250);
}

void UI_UpdateMeasurements(uint32_t voltage_mv,
                           uint32_t current_ma)
{
    uint32_t voltage_cv = (voltage_mv + 5) / 10;

    uint32_t power_cw =
        ((uint64_t)voltage_mv * current_ma + 5000) / 10000;

    lv_label_set_text_fmt(voltage_label, "%lu.%02lu V",
                          (unsigned long)(voltage_cv / 100),
                          (unsigned long)(voltage_cv % 100));

    lv_label_set_text_fmt(current_label, "%lu.%03lu A",
                          (unsigned long)(current_ma / 1000),
                          (unsigned long)(current_ma % 1000));

    lv_label_set_text_fmt(power_label, "%lu.%02lu W",
                          (unsigned long)(power_cw / 100),
                          (unsigned long)(power_cw % 100));
}