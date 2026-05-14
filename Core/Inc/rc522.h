#pragma once
#include "main.h"

// Status codes
#define MI_OK       0
#define MI_NOTAGERR 1
#define MI_ERR      2

// MFRC522 Commands
#define PCD_IDLE       0x00
#define PCD_TRANSCEIVE 0x0C
#define PICC_REQIDL    0x26
#define PICC_ANTICOLL  0x93

// Public Functions
void MFRC522_Init(void);
uint8_t MFRC522_Request(uint8_t reqMode, uint8_t *TagType);
uint8_t MFRC522_Anticoll(uint8_t *serNum);
