#include "Security_Manager.h"
#include <string.h>

static uint8_t authorized_user[MAX_USERS][UID_SİZE];
static uint8_t user_count = 0;


bool Security_CheckAccess(uint8_t *scanned_uid)
{
	if(user_count == 0 ) return false;

	for(uint8_t i = 0; i < user_count; i++)
	{
		if(memcmp(scanned_uid,authorized_user[i],UID_SİZE)==0)
		{
			return true;
		}
	}
	return false;
}

bool Security_EnrollCard(uint8_t *new_uid)
{
	if(user_count >= MAX_USERS)
	{
		return false;
	}
	memcpy(authorized_user[user_count],new_uid,UID_SİZE);
	user_count ++;

	return true;

}
