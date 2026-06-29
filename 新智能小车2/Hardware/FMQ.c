#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void FMQ_Init(void){
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP ;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_12 ;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz ;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
}
void FMQ_SY(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_12);
	Delay_ms(100);
	GPIO_SetBits(GPIOB,GPIO_Pin_12);
	Delay_ms(100);
	GPIO_ResetBits(GPIOB,GPIO_Pin_12);
	Delay_ms(100);
	GPIO_SetBits(GPIOB,GPIO_Pin_12);
	Delay_ms(700);
}
void GPIO_NInit(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP ;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_10|GPIO_Pin_11 ;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz ;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
}
void GPIO_NLED(void)
{
    // PB10ÁÁ£¬PB11Ãð
    GPIO_ResetBits(GPIOB, GPIO_Pin_10);
    GPIO_SetBits(GPIOB, GPIO_Pin_11);
    Delay_ms(150);
    
    // PB10Ãð£¬PB11ÁÁ
    GPIO_SetBits(GPIOB, GPIO_Pin_10);
    GPIO_ResetBits(GPIOB, GPIO_Pin_11);
    Delay_ms(150);
}
