#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "valve.h"
#include "motion.h"
#include "BlueTooth.h"
#include "Usart.h"
#include "IIC.h"
#include "PID.h"

uint8_t Bluetooth_byte=0;

//引脚说明：
//肌肉从左到右记为1、2、3、4（以泵的一侧为前）
//肌肉1：PA1
//肌肉2：PA2
//肌肉3：PA3
//肌肉4：PA4
//蓝牙：PB10（USART3_TX，连接蓝牙模块RX）、PB11（USART3_RX，连接蓝牙模块TX）
//OpenMV：PA9（USART1_TX，连接RX）、PA10（USART1_RX，连接TX）

PID_TypeDef motor_pid_1, motor_pid_2, motor_pid_3, motor_pid_4;

float angle_Kp=3.5,angle_Ki=0.2,angle_Kd=0.05;
uint16_t angle_error_sum=0;
uint16_t max_angle_error_sum=200;
uint16_t last_angle_error=0;

float distance_Kp=1.2,distance_Ki=0.06,distance_Kd=0.05;
uint16_t distance_error_sum=0;
uint16_t max_distance_error_sum=2000;
uint16_t last_distance_error=0;

uint16_t front_distance;
uint16_t side_distance;
uint16_t sonic_count=0;
uint16_t Time1=0,Time2=0;
uint8_t dis_flag1=0,dis_flag2=0;

uint8_t RxData;
uint8_t frame[9];
uint8_t frame_header1 = 0x2C;
uint8_t frame_header2 = 0x12;
uint8_t frame_tail = 0x5B;
uint8_t object_detected=0;
uint8_t home_detected=0;
uint8_t offset_flag=1;
uint8_t x_offset_abs;
uint16_t distance;
uint16_t dark_ratio_100;
uint8_t falg_byte;
uint8_t data_byte;
uint8_t data_count=0;
uint8_t data_renewed=0;
uint8_t data_correct=0;
uint8_t advance_order=0;

//标识符
uint8_t object_found;
uint8_t pointview_centered=0;
uint8_t distance_correct;
uint8_t grab_finished;
uint8_t home_reached;
uint8_t obstacle_stuck;
uint8_t blueteeth_working;
uint8_t process_waiting;
uint8_t track_target = 0; //0:object 1:home  初始化为寻找物体
uint8_t is_front=0;
uint8_t close_enough=0;
uint8_t turn_down=1;
uint16_t process_count=0;

uint8_t adjust_completed = 0;  // 姿态调整完成标志
uint8_t adjust_count = 0;      // 调整计数，防止过度调整
uint8_t last_offset_flag = 1;  // 上次偏移方向
uint8_t last_object_state = 0; // 上次物体状态

void close_parameters()
{
	angle_Kp=10;
	angle_Ki=0.04;
	angle_Kd=0.05;
	uint16_t angle_error_sum=0;
	uint16_t max_angle_error_sum=200;
	uint16_t last_angle_error=0;

	distance_Kp=1.8;
	distance_Ki=0.3;
	distance_Kd=0.05;
	distance_error_sum=0;
	max_distance_error_sum=600;
	last_distance_error=0;
}

void far_parameters()
{
	angle_Kp=12;
	angle_Ki=0.04;
	angle_Kd=0.05;
	uint16_t angle_error_sum=0;
	uint16_t max_angle_error_sum=200;
	uint16_t last_angle_error=0;

	distance_Kp=1.8;
	distance_Ki=0.3;
	distance_Kd=0.05;
	distance_error_sum=0;
	max_distance_error_sum=600;
	last_distance_error=0;
}

void PID_reset(void)
{
	last_angle_error=0;
	angle_error_sum=0;
	last_distance_error=0;
	distance_error_sum=0;
	motor_pid_1.LastError = motor_pid_1.SumError = 0;
	motor_pid_2.LastError = motor_pid_2.SumError = 0;
	motor_pid_3.LastError = motor_pid_3.SumError = 0;
	motor_pid_4.LastError = motor_pid_4.SumError = 0;
}

void flag_init()
{
	object_detected=0;
	home_detected=0;
	grab_finished=0;
	turn_down=1;
	close_enough=0;
	adjust_completed = 0;
	adjust_count = 0;
}

void data_init(void)
{
	for(int i=0;i<9;i++)
	{
        frame[i] = 0x00;
	}
	return;
}

void data_process_object(void)
{
	if (frame[0] != frame_header1 || frame[1] != frame_header2)
        return; // 帧头错误，丢弃
	if (frame[8] != frame_tail)
        return; // 帧尾错误，丢弃
	
	// 如果物体状态变化，重置调整计数
	if(last_object_state != frame[2]) {
		adjust_count = 0;
		adjust_completed = 0;
	}
	last_object_state = frame[2];
	
	object_detected = frame[2];
	if((frame[3]==0&&offset_flag==1)||(frame[3]==1&&offset_flag==0))
	{
		PID_reset();
		adjust_count = 0; // 偏移方向变化时重置计数
		adjust_completed = 0;
	}
    offset_flag = frame[3];
    x_offset_abs = frame[4];
    distance = frame[5] | (frame[6] << 8);
    uint8_t parity = frame[7];

    // 校验奇偶
    uint8_t check = frame[0] ^ frame[1] ^ frame[2] ^ frame[3] ^ frame[4] ^ frame[5] ^ frame[6];
    check &= 0x01;
    if (check != parity)
        return; // 校验失败，丢弃
	data_correct=1;
}

void data_process_home(void)
{
	if (frame[0] != frame_header1 || frame[1] != frame_header2)
	{
		data_correct=0;
		return; // 帧头错误，丢弃
	}
	if (frame[8] != frame_tail)
	{
		data_correct=0;
		return; // 帧头错误，丢弃
	}
	home_detected = frame[2];
	if((frame[3]==0&&offset_flag==1)||(frame[3]==1&&offset_flag==0))
		PID_reset();
    offset_flag = frame[3];
    x_offset_abs = frame[4];
    dark_ratio_100 = frame[5] | (frame[6] << 8);
    uint8_t parity = frame[7];

    // 校验奇偶
    uint8_t check = frame[0] ^ frame[1] ^ frame[2] ^ frame[3] ^ frame[4] ^ frame[5] ^ frame[6];
    check &= 0x01;
    if (check != parity)
    {
		data_correct=0;
		return; // 帧头错误，丢弃
	}
	data_correct=1;
}

void USART1_IRQHandler(void)
{
	if(USART_GetITStatus(USART1,USART_IT_RXNE) == SET)
	{
		if(data_count>8) 
		{
			data_count=0;
			data_init();
		}
		data_byte=(uint8_t)USART_ReceiveData(USART1);
		if(data_byte==frame_header1)
		{
			data_count=0;
		}
		frame[data_count]=data_byte;
		data_count++;
		if(data_count==9)
		{
			data_renewed=1;
			if(data_renewed==1)
			{
				if(track_target==0)
				{
					data_process_object();
				}
				if(track_target==1)
				{
					data_process_home();
				}
				//useful data
				data_renewed=0;
			}
		}
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
	}
}

void track_change(void)
{
	if(track_target==1)
	{
		Serial_SendByte('O');
		track_target=0;
	}
	if(track_target==0)
	{
		Serial_SendByte('H');
		track_target=1;
	}
}

// 姿态调整函数：根据偏移量调整小车方向
void adjust_attitude(void)
{
	// 只在寻找物体状态下调整姿态
	if(track_target != 0) return;
	
	// 检查数据是否有效
	if(data_correct == 0 || object_detected == 0) 
	{
		// 没有检测到物体，小幅度旋转寻找
		if(adjust_count % 4 < 2) {
			TurnLeft();  // 左转寻找
		} else {
			TurnRight(); // 右转寻找
		}
		adjust_count++;
		return;
	}
	
	// 如果物体在跟踪区域内(object_detected == 2)，已经居中了
	if(object_detected == 2) 
	{
		// 物体已经在中心区域，不需要调整
		adjust_completed = 1;
		adjust_count = 0;
		
		// 根据距离决定是否前进
		if(distance > 100) {  // 距离阈值，单位是毫米的10倍
			Forward();  // 前进
		}
		return;
	}
	
	// 物体不在中心区域，需要调整
	adjust_completed = 0;
	
	// 根据偏移量调整
	if(x_offset_abs > 15) // 偏移量较大
	{
		if(offset_flag == 0) // 物体在左侧
		{
			TurnLeft();  // 左转调整
		}
		else // 物体在右侧
		{
			TurnRight(); // 右转调整
		}
		adjust_count++;
	}
	else if(x_offset_abs > 5) // 偏移量较小
	{
		if(offset_flag == 0) // 物体在左侧
		{
			// 小幅度左转（这里用延时控制幅度）
			Valve1_Close();
			Valve2_Close();
			Delay_ms(800);  // 减少延时时间，实现小幅度转弯
			Valve1_Open();
			Valve2_Open();
			Delay_ms(2000);
		}
		else // 物体在右侧
		{
			// 小幅度右转
			Valve3_Close();
			Valve4_Close();
			Delay_ms(800);  // 减少延时时间，实现小幅度转弯
			Valve3_Open();
			Valve4_Open();
			Delay_ms(2000);
		}
		adjust_count++;
	}
	else // 偏移量很小，认为已经调整到位
	{
		adjust_completed = 1;
		adjust_count = 0;
		
		// 轻微调整后前进
		if(distance > 80) {
			Forward();
		}
	}
	
	// 防止过度调整
	if(adjust_count > 10) {
		adjust_count = 0;
		adjust_completed = 1;
	}
}

int main(void)
{
	Valve_Init();
	Bluetooth_Init();
	// Usart_Init(); // 需要初始化串口1用于OpenMV通信
	
	// 初始化标志位
	flag_init();
	
	// 初始设置为寻找物体状态
//	track_target = 0;
//	Serial_SendByte('O'); // 通知OpenMV开始物体检测
	
	while (1)
	{
		Forward();
		// 主循环：根据OpenMV数据调整姿态
		//adjust_attitude();
		
		// 检查是否需要切换目标（根据你的逻辑，可能需要添加条件触发）
		// 例如：抓到物体后切换到寻找home
		// if(grab_finished && track_target == 0) {
		//     track_change();
		// }
		
//		Delay_ms(50); // 短暂延时，避免过于频繁的调整
		
		// 以下注释掉的是蓝牙相关
		// if(Bluetooth_GetRxFlag() == 1)
		// {
		//     uint8_t cmd = Bluetooth_GetRxData();  // 修正函数名
		//     switch (cmd) {
		//         case '1':  // 前进
		//             AdvanceMotion();
		//             break;
		//         case '2':  // 左转
		//             TurnMotion();
		//             break;
		//         case '0':  // 停止
		//             Row_Init();
		//             SuctionCup_Init();
		//             break;
		//         default:
		//             // 保持原状态或不做任何操作
		//             break;
		//     }
		// }
		// Delay_ms(10);
	}
}
