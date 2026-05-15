#include "Display_Manager.h"
#include <stdio.h>


void Display_Init(void) {
    ssd1306_Init();
    // Show the first "Idle" screen immediately upon power-up
    Display_UpdateUI(STATE_IDLE, NULL);
}

void Display_UpdateUI(SystemState_t state, uint8_t *uid) {
    char buffer[32];
    ssd1306_Fill(Black); // Start with a clean canvas

    switch (state) {
        case STATE_IDLE:
            ssd1306_SetCursor(20, 15);
            ssd1306_WriteString("SYSTEM READY", Font_7x10, White);
            ssd1306_SetCursor(10, 35);
            ssd1306_WriteString("Please scan card", Font_7x10, White);
            break;

        case STATE_CARD_DETECTED:
            ssd1306_SetCursor(0, 5);
            ssd1306_WriteString("Reading Card...", Font_7x10, White);

        /*    if (uid != NULL) {
                snprintf(buffer, sizeof(buffer), "ID:%02X %02X %02X %02X",
                         uid[0], uid[1], uid[2], uid[3]);
                ssd1306_SetCursor(0, 25);
                ssd1306_WriteString(buffer, Font_7x10, White);
            }*/
            break;

        case STATE_ACCESS_GRANTED:
            ssd1306_SetCursor(20, 20);
            ssd1306_WriteString("ACCESS GRANTED", Font_7x10, White);
            break;

        case STATE_ACCESS_DENIED:
            ssd1306_SetCursor(20, 20);
            ssd1306_WriteString("ACCESS DENIED", Font_7x10, White);
            break;
    }

    ssd1306_UpdateScreen(); // Send the drawing to the physical OLED
}
