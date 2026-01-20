#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>
uint8_t Bluetooth_RxData;
uint8_t Bluetooth_RxFlag;

void Bluetooth_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;

	// TX PB10
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	// RX PB11
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   // 上拉输入
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 9600;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;

	USART_Init(USART3, &USART_InitStructure);
	
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	USART_Cmd(USART3, ENABLE);
}

void Bluetooth_SendByte(uint8_t Byte)
{
	USART_SendData(USART3,Byte);
	while(USART_GetFlagStatus(USART3,USART_FLAG_TXE) == RESET);
}

void Bluetooth_SendArray(uint8_t *Array, uint8_t Length)
{
	int i;
	for( i = 0;i < Length ;i++){
		Bluetooth_SendByte(Array[i]);
	}
}
void Bluetooth_SendString(char *String)
{
	for(int i = 0;String[i] != 0;i++){
		Bluetooth_SendByte(String[i]);
	}
}
uint32_t Bluetooth_Pow(uint32_t X,uint32_t Y)
{
	uint32_t result = 1;
	while(Y --)
	{
		result *= X;
	}
	return result;
	
}
void v_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	uint8_t Byte;
	for(i = 0; i < Length;i++)
	{
		Byte = (Number / Bluetooth_Pow(10,Length-i-1))%10;
		Bluetooth_SendByte(Byte + 0x30);	
	}	
}
int bputc(int ch,FILE *f)  //printf底层函数重映射
{
	Bluetooth_SendByte(ch);
	return ch;
}
void Bluetooth_Printf(char *format, ...)
{
	char String[100];
	va_list arg;
	va_start(arg, format);
	vsprintf(String,format,arg);
	va_end(arg);
	Bluetooth_SendString(String);
}
uint8_t Bluetooth_GetRxFlag(void)
{
	if(Bluetooth_RxFlag == 1)
	{
		Bluetooth_RxFlag = 0;
		return 1;
	}
	return 0;
}
uint8_t Bluetooth_GetRxData(void)
{
	return Bluetooth_RxData;
}

void USART3_IRQHandler(void)
{
    if(USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
    {
        Bluetooth_RxData = (uint8_t)USART_ReceiveData(USART3);
        Bluetooth_RxFlag = 1;
        USART_ClearITPendingBit(USART3, USART_IT_RXNE);
    }
}
