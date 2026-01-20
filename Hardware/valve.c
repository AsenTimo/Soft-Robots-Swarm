#include "stm32f10x.h"                  // Device header

void Valve_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);						
	
	/*设置GPIO初始化后的默认电平*/
	GPIO_ResetBits(GPIOA, GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4);
}

void Valve1_Close(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_1);
}

void Valve1_Open(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_1);
}

void Valve2_Close(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_2);
}

void Valve2_Open(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_2);
}

void Valve3_Close(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_3);
}

void Valve3_Open(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_3);
}

void Valve4_Close(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_4);
}

void Valve4_Open(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_4);
}

void Valve1_Change(void)
{
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_1) == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_1);				
	}
	else													
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_1);
	}
}

void Valve2_Change(void)
{
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_2) == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_2);				
	}
	else													
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_2);
	}
}

void Valve3_Change(void)
{
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_3) == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_3);				
	}
	else													
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_3);
	}
}

void Valve4_Change(void)
{
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_4) == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_4);				
	}
	else													
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_4);
	}
}
