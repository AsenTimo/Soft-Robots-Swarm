#include "stm32f10x.h"
#include "IIC.h"
#include <string.h>
#include "Delay.h"

// 1. 修改 SDA_OUT 和 SDA_IN 函数
void SDA_OUT(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;	
    GPIO_InitStructure.GPIO_Pin = IIC_SDA_PIN;  // 使用宏定义
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(IIC_PORT, &GPIO_InitStructure); 						
}

void SDA_IN(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;	
    GPIO_InitStructure.GPIO_Pin = IIC_SDA_PIN;  // 使用宏定义
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(IIC_PORT, &GPIO_InitStructure);
}

// 2. 修改 IIC_Init 函数
void IIC_Init(void)  // 添加 void
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStructure.GPIO_Pin = IIC_SCL_PIN | IIC_SDA_PIN;  // 使用宏定义
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(IIC_PORT, &GPIO_InitStructure);
    GPIO_SetBits(IIC_PORT, IIC_SCL_PIN | IIC_SDA_PIN);  // 使用宏定义
}

// 3. IIC起始信号
void IIC_Start(void)
{
    SDA_OUT();
    IIC_SDA_HIGH();  // 改为使用宏
    IIC_SCL_HIGH();  // 改为使用宏
    Delay_us(5);
    IIC_SDA_LOW();   // 改为使用宏
    Delay_us(2);
    IIC_SCL_LOW();   // 改为使用宏
}

// 4. IIC停止信号
void IIC_Stop(void)
{
    SDA_OUT();
    IIC_SCL_LOW();   // 改为使用宏
    IIC_SDA_LOW();   // 改为使用宏
    Delay_us(5);
    IIC_SCL_HIGH();  // 改为使用宏
    IIC_SDA_HIGH();  // 改为使用宏
    Delay_us(5);
}

// 5. IIC应答信号
void IIC_Ack(void)
{
    IIC_SCL_LOW();
    SDA_OUT();
    IIC_SDA_LOW();
    Delay_us(2);
    IIC_SCL_HIGH();
    Delay_us(2);
    IIC_SCL_LOW();
}

// 6. IIC非应答信号
void IIC_NAck(void)
{
    IIC_SCL_LOW();
    SDA_OUT();
    IIC_SDA_HIGH();
    Delay_us(2);
    IIC_SCL_HIGH();
    Delay_us(2);
    IIC_SCL_LOW();
}

// 7. 等待应答信号
u8 IIC_Wait_Ack(void)
{
    u8 Time = 0;
    SDA_IN();
    IIC_SDA_HIGH();  // 改为使用宏
    Delay_us(2);
    IIC_SCL_HIGH();  // 改为使用宏
    Delay_us(2);
    while(READ_SDA())  // 使用宏
    {
        Time++;
        if(Time > 250)
        {
            IIC_Stop();
            return 1;
        }
    }
    IIC_SCL_LOW();  // 改为使用宏
    return 0;
}

// 8. IIC发送一个字节 - 这是缺失的关键函数
void IIC_Send_Byte(u8 txd)
{
    u8 t;
    SDA_OUT();
    IIC_SCL_LOW();
    for(t = 0; t < 8; t++)
    {
        if(txd & 0x80)
            IIC_SDA_HIGH();
        else
            IIC_SDA_LOW();
        txd <<= 1;
        Delay_us(2);
        IIC_SCL_HIGH();
        Delay_us(2);
        IIC_SCL_LOW();
    }
}

// 9. IIC读取一个字节 - 这是缺失的关键函数
u8 IIC_Read_Byte(u8 ack)
{
    u8 i, receive = 0;
    SDA_IN();
    for(i = 0; i < 8; i++)
    {
        IIC_SCL_LOW();
        Delay_us(2);
        IIC_SCL_HIGH();
        receive <<= 1;
        if(READ_SDA())
            receive++;
        Delay_us(1);
    }
    if(!ack)
        IIC_NAck();
    else
        IIC_Ack();
    return receive;
}

// 10. 写一个字节到指定地址
void WriteOneByte(u16 addr, u8 data)
{
    IIC_Start();
    IIC_Send_Byte(addr); 
    IIC_Wait_Ack(); 
    IIC_Send_Byte(0xA0); 
    IIC_Wait_Ack(); 
    IIC_Send_Byte(data); 
    IIC_Wait_Ack(); 
    IIC_Stop(); 
}

// 11. ASR语音播放函数
void Asr_Speak(u8 cmd, u8 idNum)
{	
    int i;
    u8 send[2] = {0x00, 0x00};
    if(cmd == 0xFF || cmd == 0x00)
    {
        send[0] = cmd;
        send[1] = idNum;
        IIC_Start(); 
        IIC_Send_Byte(Asr_Addr << 1); 
        IIC_Wait_Ack(); 
        IIC_Send_Byte(ASR_SPEAK_ADDR); 
        IIC_Wait_Ack(); 
        for(i = 0; i < 2; ++i)
        {
            IIC_Send_Byte(send[i]);
            IIC_Wait_Ack();
        }
        IIC_Stop();
        Delay_ms(20);
    }
}

// 12. 获取ASR结果
int Asr_Result(void)  // 添加 void
{
    int result = 0;
    IIC_Start(); 
    IIC_Send_Byte(Asr_Addr << 1 | 0);  // 使用宏
    IIC_Wait_Ack(); 
    IIC_Send_Byte(ASR_RESULT_ADDR);  // 使用宏
    if (IIC_Wait_Ack()) 
    {
        IIC_Stop(); 
        return 0;
    }
    IIC_Stop(); 
    IIC_Start(); 
    IIC_Send_Byte(Asr_Addr << 1 | 1); 
    IIC_Wait_Ack(); 
    result = IIC_Read_Byte(0); 
    IIC_Stop(); 	
    Delay_ms(20);
    return result;
}
