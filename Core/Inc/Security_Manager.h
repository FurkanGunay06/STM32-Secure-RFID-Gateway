#pragma once

#include <stdint.h>
#include <stdbool.h>

#define UID_SİZE 4
#define MAX_USERS 10

bool Security_CheckAccess(uint8_t *scanned_uid);
bool Security_EnrollCard(uint8_t *new_uid);
