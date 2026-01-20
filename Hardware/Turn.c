#include "stm32f10x.h"                  // Device header
#include "FirstRow.h"
#include "SecondRow.h"
#include "ThirdRow.h"
#include "Delay.h"
#include "SuctionCup.h"

void TurnMotion(void)
{
	//此处尚未修改
	FirstRow_Big();
	Delay_s(4);
	SecondRow_Big();
	Delay_s(1);
	FirstRow_Small();
	Delay_s(4);
	ThirdRow_Big();
	Delay_s(1);
	SecondRow_Small();
	Delay_s(4);
	ThirdRow_Small();
}
