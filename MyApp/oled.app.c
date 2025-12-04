#include <oled.app.h>
uint8_t show_mode;
uint8_t identify_flag;
uint8_t reagent_flag;
void oled_init()
{
	OLED_Init();
//开启OLED显示    
	OLED_Display_On();
//清屏
	OLED_Clear();
}

void oled_task(void)
{
	//等待刷卡页面
	if(show_mode==0)
	{
		OLED_ShowCHinese(0,0,0);//请
		OLED_ShowCHinese(16,0,1);//刷
		OLED_ShowCHinese(32,0,2);//卡
		
		OLED_ShowCHinese(0,2,3);//等
		OLED_ShowCHinese(16,2,4);//待
		OLED_ShowCHinese(32,2,5);//操
		OLED_ShowCHinese(48,2,6);//作
		OLED_ShowCHinese(64,2,7);//中
		
		
	}
	
	//用户显示界面
	if(show_mode==1)
	{
			OLED_ShowCHinese_8x16(0, 0, 0);//用
			OLED_ShowCHinese_8x16(8,0, 1);//户
//			OLED_ShowCHinese_8x16(16, 0, 0);//空格	
			OLED_ShowCHinese_8x16(24, 0, 2);//教
			OLED_ShowCHinese_8x16(32,0, 3);//师
		
			OLED_ShowCHinese_8x16(0, 2, 4);//角
			OLED_ShowCHinese_8x16(8,2, 5);//色
//			OLED_ShowCHinese_8x16(16, 2, 0);//空格	
			OLED_ShowCHinese_8x16(24, 2, 6);//试
			OLED_ShowCHinese_8x16(32,2, 7);//剂
			OLED_ShowCHinese_8x16(40, 2, 8);//管
			OLED_ShowCHinese_8x16(48,2, 9);//理
			OLED_ShowCHinese_8x16(56, 2, 10);//员
			
		
			OLED_ShowCHinese_8x16(0, 4, 11);//状
			OLED_ShowCHinese_8x16(8,4, 12);//态
//			OLED_ShowCHinese_8x16(16, 4, 0);//空格	
			OLED_ShowCHinese_8x16(24, 4, 13);//请
			OLED_ShowCHinese_8x16(32,4, 14);//刷
			OLED_ShowCHinese_8x16(40, 4, 15);//试
			OLED_ShowCHinese_8x16(48,4, 16);//剂
			OLED_ShowCHinese_8x16(56, 4, 17);//卡
			
			OLED_ShowCHinese_8x16(0, 6, 18);//提
			OLED_ShowCHinese_8x16(8,6, 19);//示
//			OLED_ShowCHinese_8x16(16, 4, 0);//空格	
			OLED_ShowCHinese_8x16(24, 6, 20);//请
			OLED_ShowCHinese_8x16(32,6, 21);//在
			OLED_ShowNum(40,6,10,2,16);
			OLED_ShowCHinese_8x16(56, 6, 22);//秒
			OLED_ShowCHinese_8x16(64, 6, 23);//内
			OLED_ShowCHinese_8x16(72,6, 24);//操
			OLED_ShowCHinese_8x16(80, 6, 25);//作
			
			identify_flag=1;
	}
	
	
	
	if(show_mode==2) 
	{
			OLED_ShowCHinese_8x16(0, 0, 0);//用
			OLED_ShowCHinese_8x16(8,0, 1);//户
//			OLED_ShowCHinese_8x16(16, 0, 0);//空格	
			OLED_ShowCHinese_8x16(24, 0, 26);//学
			OLED_ShowCHinese_8x16(32,0, 27);//生
		
			OLED_ShowCHinese_8x16(0, 2, 4);//角
			OLED_ShowCHinese_8x16(8,2, 5);//色
//			OLED_ShowCHinese_8x16(16, 2, 0);//空格	
			OLED_ShowCHinese_8x16(24, 2, 6);//试
			OLED_ShowCHinese_8x16(32,2, 7);//剂
			OLED_ShowCHinese_8x16(40, 2, 28);//使
			OLED_ShowCHinese_8x16(48,2, 29);//用
			OLED_ShowCHinese_8x16(56, 2, 10);//员
			
		
			OLED_ShowCHinese_8x16(0, 4, 11);//状
			OLED_ShowCHinese_8x16(8,4, 12);//态
//			OLED_ShowCHinese_8x16(16, 4, 0);//空格	
			OLED_ShowCHinese_8x16(24, 4, 13);//请
			OLED_ShowCHinese_8x16(32,4, 14);//刷
			OLED_ShowCHinese_8x16(40, 4, 15);//试
			OLED_ShowCHinese_8x16(48,4, 16);//剂
			OLED_ShowCHinese_8x16(56, 4, 17);//卡
			
			OLED_ShowCHinese_8x16(0, 6, 18);//提
			OLED_ShowCHinese_8x16(8,6, 19);//示
//			OLED_ShowCHinese_8x16(16, 4, 0);//空格	
			OLED_ShowCHinese_8x16(24, 6, 20);//请
			OLED_ShowCHinese_8x16(32,6, 21);//在
			OLED_ShowNum(40,6,10,2,16);
			OLED_ShowCHinese_8x16(56, 6, 22);//秒
			OLED_ShowCHinese_8x16(64, 6, 23);//内
			OLED_ShowCHinese_8x16(72,6, 24);//操
			OLED_ShowCHinese_8x16(80, 6, 25);//作
			
			identify_flag=0;
	}
	
	//试剂标签1
	if(show_mode==3) 
	{
		OLED_ShowCHinese_8x16(0, 0, 6);//试
		OLED_ShowCHinese_8x16(8,0, 7);//剂
//		OLED_ShowCHinese_8x16(16, 0, 0);//空格	
		OLED_ShowCHinese_8x16(24, 0, 30);//乙
		OLED_ShowCHinese_8x16(32,0, 31);//醇
		
			OLED_ShowCHinese_8x16(0, 2, 11);//状
			OLED_ShowCHinese_8x16(8,2, 12);//态
//			OLED_ShowCHinese_8x16(16, 2, 0);//空格	
			OLED_ShowCHinese_8x16(24, 2, 32);//未
			OLED_ShowCHinese_8x16(32,2, 33);//过
			OLED_ShowCHinese_8x16(40, 2, 34);//期

			
		
			OLED_ShowCHinese_8x16(0, 4, 35);//特
			OLED_ShowCHinese_8x16(8,4, 36);//性
//			OLED_ShowCHinese_8x16(16, 4, 0);//空格	
			OLED_ShowCHinese_8x16(24, 4, 37);//易
			OLED_ShowCHinese_8x16(32,4, 38);//燃
//			OLED_ShowCHinese_8x16(40, 4, 0);//空格
			OLED_ShowCHinese_8x16(48,4, 39);//易
			OLED_ShowCHinese_8x16(56, 4, 40);//挥
			OLED_ShowCHinese_8x16(64, 4, 41);//发
			
			OLED_ShowCHinese_8x16(0, 6, 42);//提
			OLED_ShowCHinese_8x16(8,6, 43);//示
//			OLED_ShowCHinese_8x16(16, 4, 0);//空格	
			OLED_ShowCHinese_8x16(24, 6, 44);//请
			OLED_ShowCHinese_8x16(32,6, 45);//远
			OLED_ShowCHinese_8x16(40, 6, 46);//离
			OLED_ShowCHinese_8x16(48,6, 47);//火
			OLED_ShowCHinese_8x16(56, 6, 48);//源
			OLED_ShowCHinese_8x16(64, 6, 49);//使
			OLED_ShowCHinese_8x16(72,6, 50);//用
		reagent_flag=1;
	}
		
	//试剂标签2
	if(show_mode==4) 
	{
		OLED_ShowCHinese_8x16(0, 0, 6);//试
		OLED_ShowCHinese_8x16(8,0, 7);//剂
//		OLED_ShowCHinese_8x16(16, 0, 0);//空格	
		OLED_ShowCHinese_8x16(24, 0, 51);//硫
		OLED_ShowCHinese_8x16(32,0, 52);//酸
		
			OLED_ShowCHinese_8x16(0, 2, 11);//状
			OLED_ShowCHinese_8x16(8,2, 12);//态
//			OLED_ShowCHinese_8x16(16, 2, 0);//空格	
			OLED_ShowCHinese_8x16(24, 2, 53);//已
			OLED_ShowCHinese_8x16(32,2, 54);//过
			OLED_ShowCHinese_8x16(40, 2, 55);//期

			
		
			OLED_ShowCHinese_8x16(0, 4, 35);//特
			OLED_ShowCHinese_8x16(8,4, 36);//性
//			OLED_ShowCHinese_8x16(16, 4, 0);//空格	
			OLED_ShowCHinese_8x16(24, 4, 56);//强
			OLED_ShowCHinese_8x16(32,4, 57);//腐
			OLED_ShowCHinese_8x16(40, 4, 58);//蚀
			OLED_ShowCHinese_8x16(48,4, 59);//性
			
			
			OLED_ShowCHinese_8x16(0, 6, 42);//提
			OLED_ShowCHinese_8x16(8,6, 43);//示
//			OLED_ShowCHinese_8x16(16, 4, 0);//空格	
			OLED_ShowCHinese_8x16(24, 6, 60);//危
			OLED_ShowCHinese_8x16(32,6, 61);//险
			OLED_ShowCHinese_8x16(40, 6, 62);//请
			OLED_ShowCHinese_8x16(48,6, 63);//不
			OLED_ShowCHinese_8x16(56, 6, 64);//要
			OLED_ShowCHinese_8x16(64, 6, 65);//使
			OLED_ShowCHinese_8x16(72,6, 66);//用
		reagent_flag=1;
	}
	 
	if(show_mode==5)
	{
		
		OLED_ShowCHinese(0,0,8);//操
		OLED_ShowCHinese(16,0,9);//作
		OLED_ShowCHinese(32,0,10);//完
		OLED_ShowCHinese(48,0,11);//成
		
		OLED_ShowCHinese(0,2,12);//权
		OLED_ShowCHinese(16,2,13);//限
//		OLED_ShowCHinese(32,2,0);//空格
		OLED_ShowCHinese(48,2,14);//验
		OLED_ShowCHinese(64,2,15);//证
		OLED_ShowCHinese(80,2,16);//通
		OLED_ShowCHinese(96,2,17);//过
	}
	
	if(show_mode==6)
	{
		OLED_ShowCHinese(0,0,8);//操
		OLED_ShowCHinese(16,0,9);//作
		OLED_ShowCHinese(32,0,18);//终
		OLED_ShowCHinese(48,0,19);//止
		
		OLED_ShowCHinese(0,2,12);//权
		OLED_ShowCHinese(16,2,13);//限
//		OLED_ShowCHinese(32,2,0);//空格
		OLED_ShowCHinese(48,2,14);//验
		OLED_ShowCHinese(64,2,15);//证
		OLED_ShowCHinese(80,2,20);//未
		OLED_ShowCHinese(96,2,16);//通
		OLED_ShowCHinese(112,2,17);//过
	}

}

