#include "stm32f10x.h"                  // Device header

void SuctionCup_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);						
	
	/*设置GPIO初始化后的默认电平*/
	GPIO_SetBits(GPIOA, GPIO_Pin_7);
}

void Cup_On(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_7);
}

void Cup_Off(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_7);
}
