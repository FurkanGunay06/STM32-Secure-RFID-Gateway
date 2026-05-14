#include "rc522.h"

extern SPI_HandleTypeDef hspi1;

// MFRC522 Registers
#define CommandReg     0x01
#define ComIEnReg      0x02
#define ComIrqReg      0x04
#define ErrorReg       0x06
#define FIFODataReg    0x09
#define FIFOLevelReg   0x0A
#define ControlReg     0x0C
#define BitFramingReg  0x0D
#define ModeReg        0x11
#define TxControlReg   0x14
#define TxASKReg       0x15
#define TModeReg       0x2A
#define TPrescalerReg  0x2B
#define TReloadRegH    0x2C
#define TReloadRegL    0x2D

void MFRC522_WriteRegister(uint8_t addr, uint8_t val) {
    uint8_t txData[2] = { (addr << 1) & 0x7E, val };
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, txData, 2, 10);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

uint8_t MFRC522_ReadRegister(uint8_t addr) {
    uint8_t txData = ((addr << 1) & 0x7E) | 0x80;
    uint8_t rxData = 0;
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, &txData, 1, 10);
    HAL_SPI_Receive(&hspi1, &rxData, 1, 10);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
    return rxData;
}

// The Real Core Engine that handles the radio communication
uint8_t MFRC522_ToCard(uint8_t command, uint8_t *sendData, uint8_t sendLen, uint8_t *backData, uint16_t *backLen) {
    uint8_t status = MI_ERR;
    uint8_t irqEn = 0x77;
    uint8_t waitIRq = 0x30;
    uint8_t n;
    uint16_t i;

    MFRC522_WriteRegister(ComIEnReg, irqEn | 0x80);
    MFRC522_WriteRegister(ComIrqReg, 0x7F);
    MFRC522_WriteRegister(FIFOLevelReg, 0x80);

    for (i = 0; i < sendLen; i++) {
        MFRC522_WriteRegister(FIFODataReg, sendData[i]);
    }

    MFRC522_WriteRegister(CommandReg, command);
    if (command == PCD_TRANSCEIVE) {
        MFRC522_WriteRegister(BitFramingReg, MFRC522_ReadRegister(BitFramingReg) | 0x80);
    }

    i = 2000;
    do {
        n = MFRC522_ReadRegister(ComIrqReg);
        i--;
    } while ((i != 0) && !(n & 0x01) && !(n & waitIRq));

    MFRC522_WriteRegister(BitFramingReg, MFRC522_ReadRegister(BitFramingReg) & 0x7F);

    if (i != 0) {
        if (!(MFRC522_ReadRegister(ErrorReg) & 0x1B)) {
            status = MI_OK;
            n = MFRC522_ReadRegister(FIFOLevelReg);
            *backLen = n * 8;
            for (i = 0; i < n; i++) {
                backData[i] = MFRC522_ReadRegister(FIFODataReg);
            }
        }
    }
    return status;
}

void MFRC522_Init(void) {
    MFRC522_WriteRegister(CommandReg, 0x0F); // Reset
    HAL_Delay(50);
    MFRC522_WriteRegister(TModeReg, 0x8D);
    MFRC522_WriteRegister(TPrescalerReg, 0x3E);
    MFRC522_WriteRegister(TReloadRegH, 30);
    MFRC522_WriteRegister(TReloadRegL, 0);
    MFRC522_WriteRegister(TxASKReg, 0x40);
    MFRC522_WriteRegister(ModeReg, 0x3D);

    uint8_t temp = MFRC522_ReadRegister(TxControlReg);
    if ((temp & 0x03) != 0x03) MFRC522_WriteRegister(TxControlReg, temp | 0x03);
}

uint8_t MFRC522_Request(uint8_t reqMode, uint8_t *TagType) {
    uint8_t status;
    uint16_t backBits;
    MFRC522_WriteRegister(BitFramingReg, 0x07);
    TagType[0] = reqMode;
    status = MFRC522_ToCard(PCD_TRANSCEIVE, TagType, 1, TagType, &backBits);
    if ((status != MI_OK) || (backBits != 0x10)) status = MI_ERR;
    return status;
}

uint8_t MFRC522_Anticoll(uint8_t *serNum) {
    uint8_t status;
    uint16_t unLen;
    MFRC522_WriteRegister(BitFramingReg, 0x00);
    serNum[0] = PICC_ANTICOLL;
    serNum[1] = 0x20;
    status = MFRC522_ToCard(PCD_TRANSCEIVE, serNum, 2, serNum, &unLen);
    if (status == MI_OK) {
        // Validation check for 5 bytes (4 byte UID + 1 byte Checksum)
        uint8_t check = 0;
        for (int i = 0; i < 4; i++) check ^= serNum[i];
        if (check != serNum[4]) status = MI_ERR;
    }
    return status;
}
