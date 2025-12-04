#include <led_app.h>
#include <gpio.h>
uint8_t ucled[5]={1,1,1,1,1};
void led_Disp(uint8_t* led)
{
	uint8_t temp=0x00;
	static uint8_t temp_old=0x00;
	
	for(int i=0;i<5;i++)
	{
		if(led[i]) temp|=(0x01<<i);
	}
	if(temp!=temp_old)
	{
		HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,(temp&0x01)? GPIO_PIN_RESET:GPIO_PIN_SET);
		HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,(temp&0x02)? GPIO_PIN_RESET:GPIO_PIN_SET);
		HAL_GPIO_WritePin(LED2_GPIO_Port,LED2_Pin,(temp&0x04)? GPIO_PIN_RESET:GPIO_PIN_SET);
		HAL_GPIO_WritePin(LED3_GPIO_Port,LED3_Pin,(temp&0x08)? GPIO_PIN_RESET:GPIO_PIN_SET);
		HAL_GPIO_WritePin(LED4_GPIO_Port,LED4_Pin,(temp&0x10)? GPIO_PIN_RESET:GPIO_PIN_SET);
		temp_old=temp;
	}
}

void led_task(void)
{
	led_Disp(ucled);
	//	HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_RESET);
//	HAL_Delay(500);
//	HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_SET);
//	HAL_Delay(500);
}

