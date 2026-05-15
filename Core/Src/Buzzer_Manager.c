#include "Buzzer_Manager.h"

extern TIM_HandleTypeDef htim1;

void Buzzer_Success(void)
{
	 HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
	  __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,500);
	  HAL_Delay(400);
	  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
}
void Buzzer_Failure(void){

	for(uint8_t repeat=0; repeat<3; repeat++)
	{
		HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 500);
		HAL_Delay(100);
		HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
		HAL_Delay(100);

	}

}
