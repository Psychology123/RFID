#include <buffer_app.h>
#include <gpio.h>
uint8_t buffer[2]={0,0};
void buffer_Disp(uint8_t* buffer)
{
	uint8_t temp=0x00;
	static uint8_t temp_old=0x00;
	
	for(int i=0;i<2;i++)
	{
		if(buffer[i]) temp|=(0x01<<i);
	}
	if(temp!=temp_old)
	{
		HAL_GPIO_WritePin(Buffer_GPIO_Port,Buffer_Pin,(temp&0x01)? GPIO_PIN_RESET:GPIO_PIN_SET);
		temp_old=temp;
	}
}

void buffer_task()
{
	buffer_Disp(buffer);
}

