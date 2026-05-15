#pragma once

#include <stdint.h>
#include <stdbool.h>

#define UID_SIZE 4
#define MAX_USERS 10
#define MAX_NAME_LEN 16

bool Security_CheckAccess(uint8_t *scanned_uid);
bool Security_EnrollCard(uint8_t *new_uid);


typedef struct {
	uint8_t uid[4];
	char name[MAX_NAME_LEN];
	uint8_t access_rights;
} User_t ;

bool EEPROM_SaveUser(uint16_t user_index, User_t *new_user);
bool EEPROM_LoadUser(uint16_t user_index, User_t *loaded_user);
void EEPROM_UpdateUserCount(uint8_t count);
uint8_t EEPROM_ReadUserCount(void);
void Security_Init(void);
