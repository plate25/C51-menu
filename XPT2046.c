#include <REGX52.H>
#include <INTRINS.H>
#include "Delay.h"
#include "LCD1602.h"
#include "XPT2046.h"

unsigned int ADValue;
//定义引脚
sbit XPT2046_CS=P3^5;
sbit XPT2046_DIN=P3^4;
sbit XPT2046_DCLK=P3^6;
sbit XPT2046_DOUT=P3^7;


//读取ADC值函数

unsigned int XPT2046_ReadAD(unsigned char command)
{
	unsigned char i;
	unsigned int Data=0;
	XPT2046_CS=0;
	XPT2046_DCLK=0;
	for(i=0;i<8;i++)
	{
		XPT2046_DIN=command&(0x80>>i);
		XPT2046_DCLK=1;
		XPT2046_DCLK=0;
	}
		for(i=0;i<16;i++)
	{
	XPT2046_DCLK=1;
	XPT2046_DCLK=0;
	if(XPT2046_DOUT){Data|=(0x8000>>i);}
	}	
	XPT2046_CS=1;
	
	return Data>>8;
}


void ShowValue()
{
		ADValue=XPT2046_ReadAD(XPT2046_XP);
		LCD_ShowNum(2,1,ADValue,3);
		ADValue=XPT2046_ReadAD(XPT2046_YP);
		LCD_ShowNum(2,6,ADValue,3);
		ADValue=XPT2046_ReadAD(XPT2046_VBAT);
		LCD_ShowNum(2,11,ADValue,3);
		Delay(100);
}
