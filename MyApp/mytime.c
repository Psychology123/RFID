#include <mytime.h>


uint16_t time_500ms;
uint16_t time_1000ms;
uint16_t time_200ms;
uint16_t time_3000ms;
uint16_t time_10ms;
uint16_t time_20ms;



extern uint8_t Key_flag;
extern uint16_t led_flag;
void time_init()
{
	HAL_TIM_Base_Start_IT(&htim3);
	HAL_TIM_Base_Start_IT(&htim2);
}

// 正确的定时器更新中断回调函数名
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
//    if(htim == &htim3)  // 确认是TIM3的中断
//    {
//			time_500ms++;		
//			if(time_500ms>= 2000)  // 建议用>=，避免极端情况漏判
//        {
//            time_500ms = 0;
//            ucled[0] ^=1;  // 翻转LED0状态
////					my_printf(&huart1,"123:%d",Key_flag);
//				
//        }
//			
//		}
if(htim == &htim2)  // 确认是TIM2的中断
{
		time_10ms++;
		time_20ms++;
		time_500ms++;
		if(time_20ms>=10)
		{
			Key_task();
//			uart_task();
			time_10ms=0;
		}
		
		if(time_20ms>=20)
		{
//			websocket_task();
			time_20ms=0;
		}
		
//		if(time_500ms>=1000)
//		{
//			HAL_GPIO_TogglePin(GPIOC,GPIO_PIN_13);
//			time_500ms=0;
//		}
		
	if(Key_flag ==0)
	{
		led_flag = 0;
		buffer[0] = 0;
		ucled[0] = 0;
		ucled[1] = 0;
		ucled[2] = 0;
		ucled[3] = 0;
		ucled[4] = 0;
		identify_flag=0;
		reagent_flag=0;
		show_mode=0;
		
	}	
		
	if(Key_flag==1)
	{
		if (led_flag == 1)
			{
				time_1000ms++;
			if (time_1000ms >= 500)
			{
				led_flag = 0;
				buffer[0] = 0;
				ucled[1] = 0;
				ucled[2] = 0;
				time_1000ms = 0;
				my_printf(&huart1, "LED Turned Off\r\n");
				}
			}
		if((identify_flag==1)&&(reagent_flag==1))
		{
			time_3000ms++;		
			if(time_3000ms>= 1500)  // 建议用>=，避免极端情况漏判
			{
				time_3000ms = 0;
				show_mode=5;
				OLED_Clear();
			}
		
			
		}
		
		if((identify_flag==0)&&(reagent_flag==1))
		{
			time_3000ms++;		
			if(time_3000ms>= 1500)  // 建议用>=，避免极端情况漏判
			{
				time_3000ms = 0;
				show_mode=6;
				OLED_Clear();
				buffer[0] = 1;
			}
		
			
		}
		
	}

}
}
