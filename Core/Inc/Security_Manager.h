#pragma once

#include <stdint.h>
#include <stdbool.h>

#define UID_Size 4

bool Security_CheckAccess(uint8_t *scanned_uid);
