#include "stm32f10x.h"                  // STM32官方库头文件
#include "HCSR04.h"                     // 超声波驱动
#include "Delay.h"                      // 延时函数
#include "OLED.h"                       // OLED显示屏驱动
#include "Motor.h"                      // 电机驱动
#include "Key.h"                        // 按键驱动
#include "SmartCar.h"                   // 智能车总驱动
#include "Serial.h"                     // 串口/蓝牙驱动
#include "FMQ.h"                        // 蜂鸣器驱动
#include "servo.h"

// 全局变量定义
uint8_t AmbulanceMode = 0;  // 救护车模式：0关闭，1开启
uint8_t AutoAvoidFlag = 0;  // 避障模式标志：0关闭，1开启
uint8_t SafeDistance = 5;   // 避障安全距离（单位：cm），小于这个距离就避障
uint8_t KeyNum, RxData, Distance;	// 按键值、蓝牙接收值、超声波测距值
int8_t Speed = 50;		     // 电机速度（数值越大越快）

// 电机动作函数声明（告诉编译器这些函数存在）
void Car_Stop(void);          // 小车停止
void Move_Forward(void);      // 小车前进
void Move_Backward(void);     // 小车后退
void Turn_Left(void);         // 小车左转
void Turn_Right(void);        // 小车右转
void Clockwise_Rotation(void);// 小车原地旋转

int main(void)
{
	/*==================== 模块初始化 ====================*/
	OLED_Init();		        // OLED屏幕初始化
	SmartCar_Init();	        // 智能车电机初始化
	Key_Init();			        // 按键初始化
	HCSR04_Init();		        // 超声波模块初始化
	Serial_Init();		        // 蓝牙串口初始化
	FMQ_Init();			        // 蜂鸣器初始化
	GPIO_NInit();		        // 自定义GPIO初始化（灯等）
	Servo_Init();
	Servo_Set_Angle(1500);  // 舵机上电中位（必须加！）
	
	/*==================== 开机显示 ====================*/
	OLED_Clear();                              // 清屏
	OLED_ShowString(1,1,"Ready!");             // 第一行显示：准备就绪
	OLED_ShowString(2,1,"Avoid:OFF");          // 第二行显示：避障关闭
	
	// 默认关闭部分LED
	GPIO_SetBits(GPIOB,GPIO_Pin_12);
	 GPIO_ResetBits(GPIOB, GPIO_Pin_11);
	GPIO_ResetBits(GPIOB, GPIO_Pin_10);
	GPIO_WriteBit(GPIOB,GPIO_Pin_0,Bit_SET);
	
	/*==================== 主循环 ====================*/
	while (1)
	{
		//==================== 1. 蓝牙指令接收与处理 ====================
		if(Serial_GetRxFlag()==1)  // 如果蓝牙收到数据
		{
			RxData=Serial_GetRxData();  // 取出收到的数据
// 机械爪子：0x37 夹紧，0x38 张开
if(RxData == 0x36){            // 0x36 → 爪子夹紧
    Servo_Set_Angle(2200);    // TIM3_CH4 → PB1 控制舵机
    OLED_Clear();
    OLED_ShowString(1,1,"Claw: CLOSE");
}
if(RxData == 0x37){            // 0x37 → 爪子张开
    Servo_Set_Angle(500);
    OLED_Clear();
    OLED_ShowString(1,1,"Claw: OPEN");
}
			// -------- 救护车模式控制 --------
			if (RxData == 0x38) {       // 收到指令0x38：打开救护车模式
				AmbulanceMode = 1;  
			}
			else if (RxData == 0x39) {  // 收到指令0x39：关闭救护车模式
				AmbulanceMode = 0;  
				// 同时关闭LED
				GPIO_SetBits(GPIOB, GPIO_Pin_12); 
				GPIO_ResetBits(GPIOB, GPIO_Pin_11);
				GPIO_ResetBits(GPIOB, GPIO_Pin_10);				

			}
			
			// -------- 手动控制小车（收到指令后自动退出避障模式） --------
			if(RxData==0x40){            // 后退
				AutoAvoidFlag = 0;       // 关闭避障
				Move_Forward();
				OLED_Clear();
				OLED_ShowString(1,1,"Forward ");
				OLED_ShowString(4,1,"Avoid:OFF");
			}
			if(RxData==0x41){            // 前进
				AutoAvoidFlag = 0;
				Move_Backward();//前进
				OLED_Clear();
				OLED_ShowString(1,1,"Backward ");
				OLED_ShowString(4,1,"Avoid:OFF");
			}
			if(RxData==0x42){            // 停止
				AutoAvoidFlag = 0;
				Car_Stop();
				OLED_Clear();
				OLED_ShowString(1,1,"Stop     ");
				OLED_ShowString(4,1,"Avoid:OFF");
			}
			if(RxData==0x43){            // 左转
				AutoAvoidFlag = 0;
				Turn_Left();
				OLED_Clear();
				OLED_ShowString(1,1,"Left     ");
				OLED_ShowString(4,1,"Avoid:OFF");
			}
			if(RxData==0x44){            // 右转
				AutoAvoidFlag = 0;
				Turn_Right();
				OLED_Clear();
				OLED_ShowString(1,1,"Right    ");
				OLED_ShowString(4,1,"Avoid:OFF");
			}
			if(RxData==0x45){            // 原地旋转
				AutoAvoidFlag = 0;
				Clockwise_Rotation();
			}
			
			// -------- 单次测距指令 --------
			if(RxData==0x46){
				Distance=HCSR04_Distance();  // 获取一次距离
				OLED_Clear();
				OLED_ShowString(1,1,"Distance:");
				OLED_ShowNum(2,1,Distance,3);
				if(Distance>=10){            // 距离>=10cm显示NO
					OLED_ShowString(3,1,"NO ");
				}else{                        // 距离<10cm显示YES
					OLED_ShowString(3,1,"YES");
				}
			}
			
			// -------- 开启避障模式 --------
			if(RxData==0x34){ 
				AutoAvoidFlag = 1;           // 打开避障标志
				OLED_Clear();
				OLED_ShowString(1,1,"Avoid:ON ");
				OLED_ShowString(2,1,"SafeDist:");
				OLED_ShowNum(2,10,SafeDistance,2);
				Speed = 20;                  // 避障时降低速度，更稳
				Move_Backward();             // 开启后先前进
			}
			
			// -------- 关闭避障模式 --------
			if(RxData==0x35){ 
				AutoAvoidFlag = 0;           // 关闭避障标志
				Car_Stop();                  // 停车
				OLED_Clear();
				OLED_ShowString(1,1,"Avoid:OFF");
				Speed = 50;                  // 恢复正常速度
			}
		}
		
		//==================== 2. 救护车模式执行 ====================
		if (AmbulanceMode == 1) {  // 如果开启了救护车模式
			FMQ_SY();               // 蜂鸣器响警报
			GPIO_NLED();            // LED闪烁
		}
		
		//==================== 3. 自动避障模式（核心） ====================
		if(AutoAvoidFlag == 1)  // 如果避障模式已开启
		{
// 只测1次，不循环，速度飞快
    Distance = HCSR04_Distance();

    // 只在距离变化时刷新OLED，不疯狂清屏
    static uint8_t lastDist = 0;
    if(Distance != lastDist)
    {
        OLED_ShowNum(1,6,Distance,3);
        OLED_ShowNum(2,6,SafeDistance,2);
        lastDist = Distance;
    }
			
			//======== 避障判断：前方距离 < 安全距离 → 执行避障 ========
			if(Distance < SafeDistance)	
			{
				OLED_ShowString(3,7,"AVOID");  // 状态：避障中
				
				Car_Stop();                    // 1. 先停车
				Delay_ms(200);
				
				Move_Forward();              // 2. 后退，躲开障碍物
				Delay_ms(600);                 // 后退持续时间
				Car_Stop();                    // 停车
				Delay_ms(200);
				
				Turn_Left();                   // 3. 左转，绕过障碍
				Delay_ms(1000);                // 左转持续时间
				Car_Stop();                    // 停车
				Delay_ms(200);
				
				// 如果距离特别近，再额外后退一段
				if(Distance < (SafeDistance/2))
				{
					Move_Forward();
					Delay_ms(400);
					Car_Stop();
					Delay_ms(200);
				}
				
				 Move_Backward();             // 避障完成，继续前进
			}
			else  //======== 距离安全，正常前进 ========
			{
				OLED_ShowString(3,7,"GO  ");  // 状态：前进
				Move_Backward();//前进          
			}
		}
		
		//==================== 4. 非避障模式：实时显示距离 ====================
		if(AutoAvoidFlag == 0)
		{
			Distance = HCSR04_Distance();  // 获取距离
			OLED_Clear();
			OLED_ShowString(1,1,"Distance:");
			OLED_ShowNum(1,10,Distance,3);
			OLED_ShowString(2,1,"Avoid:OFF");
			Delay_ms(200);  // 刷新间隔
		}
	}
}
