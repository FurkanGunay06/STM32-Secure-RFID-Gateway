#include "Log_Manager.h"
#include "string.h"
#include <stdio.h>

extern UART_HandleTypeDef huart1;

void Log_Message(char *msg)
{
	char terminal_msg[100];

	snprintf(terminal_msg,sizeof(terminal_msg),"[LOG] %s\r\n",msg);
	HAL_UART_Transmit(&huart1, (uint8_t*)terminal_msg, strlen(terminal_msg), 100);
}
