#include "stm32f10x.h"                  // Device header
#include "FirstRow.h"
#include "SecondRow.h"
#include "ThirdRow.h"
#include "Delay.h"

void Row_Init(void)
{
	FirstRow_Init();
	SecondRow_Init();
	ThirdRow_Init();
}

void Advance2Motion(void)
{
	FirstRow_Big();
	Delay_ms(1500);
//	SecondRow_Big();
//	Delay_s(1);
	FirstRow_Small();
	Delay_ms(3000);
//	ThirdRow_Big();
//	Delay_s(1);
//	SecondRow_Small();
//	Delay_s(3);
//	ThirdRow_Small();
}

void Advance1Motion(void)
{
	FirstRow_Big();
	Delay_ms(1000);
//	SecondRow_Big();
//	Delay_s(1);
	FirstRow_Small();
	Delay_ms(1500);
//	ThirdRow_Big();
//	Delay_s(1);
//	SecondRow_Small();
//	Delay_s(3);
//	ThirdRow_Small();
}

void AdvanceEx(void)
{
	SecondRow_Big();
	FirstRow_Small();
	Delay_ms(1800);
	FirstRow_Big();
	SecondRow_Small();
	Delay_ms(1500);
//	ThirdRow_Big();
//	Delay_s(1);
//	SecondRow_Small();
//	Delay_s(3);
//	ThirdRow_Small();
}

void Advance4Motion(void)
{
	FirstRow_Big();
	SecondRow_Big();
	Delay_ms(1500);
//	SecondRow_Big();
//	Delay_s(1);
	FirstRow_Small();
	SecondRow_Small();
	Delay_ms(3000);
//	ThirdRow_Big();
//	Delay_s(1);
//	SecondRow_Small();
//	Delay_s(3);
//	ThirdRow_Small();
}
