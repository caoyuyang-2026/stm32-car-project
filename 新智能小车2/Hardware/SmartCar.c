#include "stm32f10x.h"                  // Device header
#include "Motor.h"

void SmartCar_Init(void)
{
	Motor_Init();
}

void Move_Forward(void)
{
	LeftMotor_SetSpeed(50);
 RightMotor_SetSpeed(50);
}
void Move_Backward(void)
{
	LeftMotor_SetSpeed(-50);
 RightMotor_SetSpeed(-50);
}
void Car_Stop(void)
{
	LeftMotor_SetSpeed(0);
 RightMotor_SetSpeed(0);
}

void Turn_Right(void)
{
	LeftMotor_SetSpeed(10);
 RightMotor_SetSpeed(50);
}
void Turn_Left(void)
{
	LeftMotor_SetSpeed(50);
 RightMotor_SetSpeed(10);
}
void Clockwise_Rotation(void)
{
	LeftMotor_SetSpeed(50);
 RightMotor_SetSpeed(-50);
}
void CounterClockwise_Rotation(void)
{
	LeftMotor_SetSpeed(-50);
 RightMotor_SetSpeed(50);
}
