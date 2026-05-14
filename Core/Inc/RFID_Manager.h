#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef struct {
	uint8_t uid[5];
	bool isCardPresent;
} RFID_Card_t;


void RFID_Init(void);
bool RFID_ScanCard(RFID_Card_t *card);


