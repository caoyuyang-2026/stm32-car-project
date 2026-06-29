#include "stm32f10x.h"                  
#include "Delay.h"

void HCSR04_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
    GPIO_InitTypeDef GPIO_InitStructure;
    // Trig PB14 推挽输出
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
	
    // Echo PB15 浮空输入
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 你代码里TIM1根本没用到，直接删掉，避免干扰
}

uint8_t HCSR04_Distance(void)
{
    uint32_t time = 0;

    // 触发时序标准
    GPIO_ResetBits(GPIOB, GPIO_Pin_14);
    Delay_us(20);
    GPIO_SetBits(GPIOB, GPIO_Pin_14);
    Delay_us(15);
    GPIO_ResetBits(GPIOB, GPIO_Pin_14);

    // 等待回波变高 超时返回255(超量程)
    time = 0;
    while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0)
    {
        Delay_us(1);
        time++;
        if (time > 60000) 
        {
            return 255;
        }
    }

    // 测量高电平时长
    time = 0;
    while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 1)
    {
        Delay_us(1);
        time++;
        if (time > 60000) 
        {
            return 255;
        }
    }

    // 标准计算公式
    uint16_t dist_cm = time / 58;
    // 距离为0判定无效，返回255
    if(dist_cm < 1)  return 255;
    if(dist_cm > 255) return 255;

    return (uint8_t)dist_cm;
}
