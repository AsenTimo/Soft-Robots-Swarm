#include "stm32f10x.h"                  // Device header
#include "valve.h"
#include "Delay.h"

void Forward(void)
{
	Valve1_Close();
	Valve2_Close();
	Valve3_Close();
	Valve4_Close();
	Delay_ms(1500);
	Valve1_Open();
	Valve2_Open();
	Valve3_Open();
	Valve4_Open();
	Delay_ms(3000);
}

void TurnLeft(void)
{
	Valve1_Close();
	Valve2_Close();
	Delay_ms(1500);
	Valve1_Open();
	Valve2_Open();
	Delay_ms(3500);
}

void TurnRight(void)
{
	Valve3_Close();
	Valve4_Close();
	Delay_ms(1500);
	Valve3_Open();
	Valve4_Open();
	Delay_ms(3000);
}

void Test(void)
{
	Valve4_Close();
	Delay_ms(1500);
	Valve4_Open();
	Delay_ms(3500);
}