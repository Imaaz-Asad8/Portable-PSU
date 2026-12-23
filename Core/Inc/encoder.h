#ifndef ENCODER_H
#define ENCODER_H

#include "stm32f4xx_hal.h"
#include <stdbool.h>

HAL_StatusTypeDef Encoder_Init(void);

void Encoder_Update(void);

int32_t Encoder_Delta(void);

bool Encoder_Pressed(void);

bool Encoder_Event(void);

#endif
