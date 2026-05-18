#include <REGX52.H>
#include "LCD1602.h"
#include "DS1302.h"
#include "DS18B20.h"
#include "Delay.h"
#include "Key.h"
#include "Timer0.h"
#include "Timer1.h"
#include "XPT2046.h"
#include "song.h"
#include "MATRIXKEY.h"


sbit Buzzer=P2^5;
sbit Motor=P1^0;
 // 菜单主页 
unsigned char Page = 0; 
 // 按键值
unsigned char xdata KeyNum,MaxNum,Max_Temp; 
//各种标志位
bit Clk_Init_Flag=0;
bit Temp_Init_Flag=0;
bit Sun_Init_Flag=0;
bit Fan_Timer1_Flag=0;
bit Music_Timer1_Flag=0;
//Fan相关参数
unsigned char Fan_Num,Fan_Speed,Compare;

void Exit()
{
	KeyNum=Key();
	if(KeyNum==1)
	{
		LCD_Init();
		Page=0;
		Fan_Speed=0;
		Compare=0;
		Clk_Init_Flag=0;
		Temp_Init_Flag=0;
		Sun_Init_Flag=0;
		Fan_Timer1_Flag=0;
    Music_Timer1_Flag=0;
		ET1 = 0;//从Fan出来后，定时器1关掉
	}
}

void Function_Select()
{
	LCD_ShowString(1,1,"CLK Temp Fan Sun" );
	LCD_ShowString(2,1,"Music Pick:");
	MaxNum=MatrixKey_Key();
	if(MaxNum)
	{
		if(MaxNum>=1 && MaxNum<=5)
		{
			Max_Temp=MaxNum;
			LCD_ShowNum(2,15,Max_Temp,1);
		}	
		else if(MaxNum==12)
		{
			if(Max_Temp)
			{
				Page=Max_Temp;
				LCD_Init();
			}
		}
	}
}

void CLK()
{
	Exit();
	if(Clk_Init_Flag==0)
	{
		DS1302_Init();//只需一次
		DS1302_SetTime();
		Clk_Init_Flag=1;
	}
	DS1302_ShowTime();
}

void Temp()
{
	Exit();
	if(Temp_Init_Flag==0)
	{
		LCD_ShowString(1,1,"Temperature:");
		Temp_Init_Flag=1;
	}
	DS18B20_ShowT();
}

void Sun()
{
	Exit();
	if(Sun_Init_Flag==0)
	{
		LCD_ShowString(1,1,"ADJ");
	  LCD_ShowString(1,6,"NTC");
	  LCD_ShowString(1,11,"GR");
		Sun_Init_Flag=1;
	}
	ShowValue();
}
void Fan()
{
	Fan_Timer1_Flag=1;
	Timer1_Init();
	Exit();
	Fan_Num=MatrixKey_Key();
	if(Fan_Num==10||(Fan_Num>=1&&Fan_Num<=3))
	{
		if(Fan_Num==10){Fan_Speed=0,Compare=0;}
		if(Fan_Num==1){Fan_Speed=1,Compare=50;}
		if(Fan_Num==2){Fan_Speed=2,Compare=75;}
		if(Fan_Num==3){Fan_Speed=3,Compare=100;}
	}
	LCD_ShowString(1,1,"Fan Speed:");
	LCD_ShowNum(1,11,Fan_Speed,1);
}

void Music_Play()
{
	Music_Timer1_Flag=1;
	Timer1_Init();
	Exit();
	Play_Song();
	LCD_ShowString(1,1,"Castle in the Sky") ;
}

void main()
{
	
	//日期
	LCD_Init();
	Timer0_Init();
	while(1)
	{
		if(Page==0)
		{
			Function_Select();
		}
		else if(Page==1)
		{
			CLK();
		}
		else if(Page==2)
		{
			Temp();
		}
		else if(Page==3)
		{
			Fan();
		}
		else if(Page==4)
		{
			Sun();
		}
		else if(Page==5)
		{
			Music_Play();
		}
	}
}


void Timer0_Routine() interrupt 1
{
	static unsigned int T0Count1;
	static unsigned int T0Count2;
	TL0 = 0x18;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值
	T0Count1++;
	if(T0Count1>=20)
	{
		T0Count1=0;
		MartrixKey_Loop();//每20ms调用一次按键驱动函数
	}
	T0Count2++;
	if(T0Count2>=60)
	{
		T0Count2=0;
		Key_Loop();	//每60ms调用一次按键驱动函数
	}
}
void Timer1_Routine() interrupt 3  
{
	if(Fan_Timer1_Flag)
	{
		static unsigned int T1Count;
		T1Count++;
		T1Count%=100;
		TL1 = 0x9C;				//设置定时初始值
		TH1 = 0xFF;				//设置定时初始值
		if(T1Count<Compare)     
		{
			Motor=1;           
		}
		else
		{
			Motor=0;
		}
	}
	if(Music_Timer1_Flag)
	{
		if(FreqTable[FreqSelect])
		{
			TL1 = FreqTable[FreqSelect]%256;	
			TH1 = FreqTable[FreqSelect]/256;
			Buzzer=!Buzzer;
		}
	}
}






