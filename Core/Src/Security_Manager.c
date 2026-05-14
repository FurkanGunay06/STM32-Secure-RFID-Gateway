#include "Security_Manager.h"
#include <string.h>

// ID:11 08 FD 5D
// B5 DB 60 06
static const uint8_t MASTER_UID[UID_Size] = {0x11,0x08,0xFD,0x5D};

bool Security_CheckAccess(uint8_t *scanned_uid) {
    // memcmp compares 'UID_SIZE' bytes of memory.
    // It returns 0 if the two memory blocks are identical.
    if (memcmp(scanned_uid, MASTER_UID, UID_Size) == 0) {
        return true; // The bytes match perfectly
    }
    return false;    // At least one byte is different
}
