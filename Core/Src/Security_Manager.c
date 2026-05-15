#include "Security_Manager.h"
#include <string.h>
#include <stdio.h>
#include "main.h"

// 1. The ONLY global variable we keep in RAM.
static uint8_t user_count = 0;
extern I2C_HandleTypeDef hi2c1;

// --- INITIALIZATION ---
void Security_Init(void)
{
    // Sync the local RAM variable with the persistent EEPROM storage
    user_count = EEPROM_ReadUserCount();

    char init_msg[40];
    snprintf(init_msg, sizeof(init_msg), "SYSTEM: %d users loaded from EEPROM.", user_count);
    Log_Message(init_msg);
}

// --- CORE SECURITY LOGIC ---
bool Security_CheckAccess(uint8_t *scanned_uid)
{
    if (user_count == 0) return false;

    User_t temp_user;

    // Iterate through the EEPROM slots
    for (uint8_t i = 0; i < user_count; i++)
    {
        if (EEPROM_LoadUser(i, &temp_user) == true)
        {
            // Compare the scanned UID with the UID pulled from the EEPROM
            if (memcmp(scanned_uid, temp_user.uid, UID_SIZE) == 0)
            {
                return true; // Match found
            }
        }
    }
    return false; // No match found in the entire database
}

bool Security_EnrollCard(uint8_t *new_uid)
{
    if (user_count >= MAX_USERS)
    {
        Log_Message("ERROR: Database Full.");
        return false;
    }

    // 1. Create a temporary user struct and populate it
    User_t temp_user;
    memcpy(temp_user.uid, new_uid, UID_SIZE);
    snprintf(temp_user.name, MAX_NAME_LEN, "User_%d", user_count);
    temp_user.access_rights = 1;

    // 2. Attempt to save the user to the physical EEPROM
    if (EEPROM_SaveUser(user_count, &temp_user) == true)
    {
        // 3. Only update the count if the physical write succeeded
        user_count++;
        EEPROM_UpdateUserCount(user_count);
        return true;
    }

    Log_Message("ERROR: EEPROM Write Failed.");
    return false;
}

// --- HARDWARE ABSTRACTION LAYER (EEPROM) ---
bool EEPROM_SaveUser(uint16_t user_index, User_t *new_user)
{
    uint16_t memory_address = 16 + (user_index * sizeof(User_t));

    if (HAL_I2C_Mem_Write(&hi2c1, 0xA0, memory_address, I2C_MEMADD_SIZE_16BIT, (uint8_t *)new_user, sizeof(User_t), 100) == HAL_OK)
    {
        HAL_Delay(5);
        return true;
    }
    return false;
}

bool EEPROM_LoadUser(uint16_t user_index, User_t *loaded_user)
{
    uint16_t memory_address = 16 + (user_index * sizeof(User_t));

    if (HAL_I2C_Mem_Read(&hi2c1, 0xA0, memory_address, I2C_MEMADD_SIZE_16BIT, (uint8_t *)loaded_user, sizeof(User_t), 100) == HAL_OK)
    {
        return true;
    }
    return false;
}

void EEPROM_UpdateUserCount(uint8_t count)
{
    if (HAL_I2C_Mem_Write(&hi2c1, 0xA0, 0x0000, I2C_MEMADD_SIZE_16BIT, &count, 1, 100) == HAL_OK)
    {
        HAL_Delay(5);
    }
}

uint8_t EEPROM_ReadUserCount(void)
{
    uint8_t count = 0;

    if (HAL_I2C_Mem_Read(&hi2c1, 0xA0, 0x0000, I2C_MEMADD_SIZE_16BIT, &count, 1, 100) == HAL_OK)
    {
        if (count == 0xFF)
        {
            count = 0;
            EEPROM_UpdateUserCount(count);
            Log_Message("SYSTEM: EEPROM formatted. User count initialized to 0.");
        }
        return count;
    }
    return 0;
}
