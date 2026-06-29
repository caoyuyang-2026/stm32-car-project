#ifndef __SERVO_H
#define __SERVO_H


// 爪子角度参数 按需微调
#define CLAW_OPEN  500   // 爪子完全张开
#define CLAW_CLOSE 2200  // 爪子夹紧，别超过2500避免憋坏舵机
void Servo_Init(void);
void Servo_Set_Angle(uint16_t duty);

#endif
