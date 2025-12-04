#include <Key.h>
uint8_t Key_flag;
uint8_t Key_Val,Key_Down,Key_Up,Key_Old;
uint8_t Key_Read(void)
{
	uint8_t temp=0;
	if(HAL_GPIO_ReadPin(KEY_GPIO_Port,KEY_Pin)==GPIO_PIN_RESET) temp=4;
	if(HAL_GPIO_ReadPin(KEY1_GPIO_Port,KEY1_Pin)==GPIO_PIN_RESET) temp=5;
	if(HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET) temp=6;
	if(HAL_GPIO_ReadPin(KEY3_GPIO_Port,KEY3_Pin)==GPIO_PIN_RESET) temp=7;
	return temp;

}
void Key_task(void)
{
	Key_Val=Key_Read();
	Key_Down=Key_Val&(Key_Val^Key_Old);
	Key_Up=~Key_Val&(Key_Val^Key_Old);
	Key_Old=Key_Val;
	
		if (Key_Down == 4)
		{		
				Key_flag^=1;
				OLED_Clear();
		}

		if (Key_Down == 5)
		{		
				ucled[1]^=1;
				OLED_Clear();
		}
		
		if (Key_Down == 6)
		{		
				ucled[2]^=1;
				OLED_Clear();
		}
		
		if (Key_Down == 7)
		{		
				ucled[3]^=1;
				OLED_Clear();
		}
	
}
