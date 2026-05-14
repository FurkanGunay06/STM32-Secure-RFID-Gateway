#include "RFID_Manager.h"
#include "rc522.h"


void RFID_Init(void)
{
	MFRC522_Init();
}


bool RFID_ScanCard(RFID_Card_t *card) {
    // 1. Reset the state
    card->isCardPresent = false;

    // 2. Check if a physical card is near the antenna
    if (MFRC522_Request(PICC_REQIDL, card->uid) == MI_OK) {

        // 3. If card is found, try to read its 5-byte UID (Anti-collision)
        if (MFRC522_Anticoll(card->uid) == MI_OK) {
            card->isCardPresent = true;
            return true;
        }
    }

    return false;
}
