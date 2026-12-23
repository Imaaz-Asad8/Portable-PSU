#include "encoder.h"
#include "main.h"
#include "stm32f4xx_hal.h"
#include "tim.h"

#define COUNTS_PER_DETENT 4
#define DEBOUNCE_TIME 20

static uint32_t last_count = 0;
static uint32_t current_count = 0;
static int32_t delta = 0;
static int32_t partial_counts = 0;

static bool press_event = false;
static bool debounced_state = false;
static bool last_raw_state = false;

static uint32_t last_change_time = 0;

HAL_StatusTypeDef Encoder_Init(void) {

  HAL_StatusTypeDef error;

  error = HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);

  if (error != HAL_OK) {
    return error;
  }

  __HAL_TIM_SET_COUNTER(&htim2, 0);

  last_count = 0;
  current_count = 0;
  delta = 0;
  partial_counts = 0;

  last_raw_state =
      (HAL_GPIO_ReadPin(ENC_SW_GPIO_Port, ENC_SW_Pin) == GPIO_PIN_RESET);

  debounced_state = last_raw_state;
  last_change_time = HAL_GetTick();
  press_event = false;

  return error;
}

void Encoder_Update(void) {

  current_count = __HAL_TIM_GET_COUNTER(&htim2);

  int32_t raw_delta = (int32_t)(current_count - last_count);

  last_count = current_count;

  partial_counts += raw_delta;

  delta += partial_counts / COUNTS_PER_DETENT;

  partial_counts %= COUNTS_PER_DETENT;

  bool raw_state =
      (HAL_GPIO_ReadPin(ENC_SW_GPIO_Port, ENC_SW_Pin) == GPIO_PIN_RESET);

  uint32_t now = HAL_GetTick();

  if (last_raw_state != raw_state) {

    last_raw_state = raw_state;
    last_change_time = now;
  }

  if ((now - last_change_time) >= DEBOUNCE_TIME) {

    if (raw_state != debounced_state) {
      debounced_state = raw_state;

      if (debounced_state) {

        press_event = true;
      }
    }
  }
}

int32_t Encoder_Delta(void) {

  int32_t result = delta;
  delta = 0;

  return result;
}

bool Encoder_Pressed(void) { return debounced_state; }

bool Encoder_Event(void) {

  bool result = press_event;
  press_event = false;
  return result;
}
