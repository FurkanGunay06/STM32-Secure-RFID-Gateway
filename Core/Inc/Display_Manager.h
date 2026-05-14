#pragma once

#include "ssd1306.h"
#include <stdio.h>
#include "ssd1306_fonts.h"

typedef enum {
	STATE_IDLE,
	STATE_CARD_DETECTED,
	STATE_ACCESS_GRANTED,
	STATE_ACCESS_DENIED
} SystemState_t;

void Display_Init();

void Display_UpdateUI(SystemState_t state, uint8_t *uid);
