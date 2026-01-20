#ifndef __IIC_H
#define __IIC_H

#include "stm32f10x.h"

// 1. 添加类型定义
typedef unsigned char u8;
typedef unsigned short u16;

// 2. 引脚定义
#define IIC_SDA_PIN     GPIO_Pin_1      // 根据实际硬件连接修改
#define IIC_SCL_PIN     GPIO_Pin_12     // 根据实际硬件连接修改
#define IIC_PORT        GPIOB

// 3. 引脚操作宏
#define IIC_SDA_HIGH()  GPIO_SetBits(IIC_PORT, IIC_SDA_PIN)
#define IIC_SDA_LOW()   GPIO_ResetBits(IIC_PORT, IIC_SDA_PIN)
#define IIC_SCL_HIGH()  GPIO_SetBits(IIC_PORT, IIC_SCL_PIN)
#define IIC_SCL_LOW()   GPIO_ResetBits(IIC_PORT, IIC_SCL_PIN)
#define READ_SDA()      GPIO_ReadInputDataBit(IIC_PORT, IIC_SDA_PIN)

// 4. ASR模块相关定义（根据实际模块手册修改）
#define Asr_Addr        0x40    // 示例：ASR模块地址
#define ASR_SPEAK_ADDR  0x01    // 示例：语音播放寄存器地址
#define ASR_RESULT_ADDR 0x02    // 示例：结果寄存器地址

// 5. 函数声明（补充完整参数）
void SDA_OUT(void);
void SDA_IN(void);
void IIC_Init(void);
void IIC_Start(void);
void IIC_Stop(void);
void IIC_Ack(void);
void IIC_NAck(void);
u8 IIC_Wait_Ack(void);
void IIC_Send_Byte(u8 txd);
u8 IIC_Read_Byte(u8 ack);
void WriteOneByte(u16 addr, u8 data);
void Asr_Speak(u8 cmd, u8 idNum);
int Asr_Result(void);

#endif
