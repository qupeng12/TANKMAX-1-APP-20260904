#include "myapp.h"

/* Private variables----------------------------------------------------------*/

static void Start(void);                    //起始信号
static void Stop(void);                     //停止信号
static ACK_enum_t Write_Byte(uint8_t);      //写字节
static uint8_t Read_Byte(ACK_enum_t);       //读字节
static void I2C_Delay_us(uint8_t);          //延时微秒
/* Public variables-----------------------------------------------------------*/

I2C_Th_t I2C_Th =
{
    Start,          //void (*Start)(void);//I2C起始信号
    Stop,           //void (*Stop)(void);//I2C停止信号
    Write_Byte,     //ACK_enum_t (*Write_Byte)(uint8_t);//I2C写字节
    Read_Byte       //uint8_t (*Read_Byte)(ACK_enum_t);//I2C读字节
};
/*
    * @name   Start
    * @brief  I2C起始信号
    * @param  None
    * @retval None
*/
static void Start(void)
{
    //SCL为高电平，SDA的下降沿为I2C的起始信号
    SET_SCL_TH();
    SET_SDA_TH();
    I2C_Delay_us(2); //稳定信号
    CLR_SDA_TH();
    I2C_Delay_us(2);//稳定信号
}
/*
    * @name   Stop
    * @brief  I2C停止信号
    * @param  None
    * @retval None
*/
static void Stop(void)
{
    //SCL为高电平，SDA的上升沿为I2C的停止信号
    SET_SCL_TH();
    CLR_SDA_TH();
    I2C_Delay_us(2);
    SET_SDA_TH();
    I2C_Delay_us(2);
}
/*
    * @name   Write_Byte
    * @brief  I2C写字节
    * @param  WR_Byte -<待写入的数据
    * @retval ACK_enum_t ->从机应答值
*/
static ACK_enum_t Write_Byte(uint8_t ucWR_Byte)
{
    uint8_t ucI, ucT = 200;
    //SCL为低电平时，SDA准备数据，接着SCL为高电平，读取SDA数据
    for(ucI = 0;ucI < 8;ucI++)
    {
        CLR_SCL_TH();
        I2C_Delay_us(2);
        //主机SDA准备数据
        if((ucWR_Byte & BIT7) == BIT7) //BIT7为1000 0000 ，如果WR_Byte的第8位也为1即1xxx xxxx,那么SDA置1，否则置0
            SET_SDA_TH();
        else
            CLR_SDA_TH();
        ucWR_Byte <<= 1;
        I2C_Delay_us(2);
        //SCL置1，传输数据
        SET_SCL_TH();
        I2C_Delay_us(2);
    }
    //时钟线置0，为释放SDA做准备
    CLR_SCL_TH();
    //释放SDA，等待从机应答（前提是SCL为低电平）
    SET_SDA_TH();
    I2C_Delay_us(1);
    //时钟线置1，为读取从机的应答做准备
    SET_SCL_TH();
    I2C_Delay_us(1);
    //读取从机的应答信号
    while(READ_SDA_TH() != 0)
    {
        ucT--;
        I2C_Delay_us(1);
        if(ucT == 0)
        {
            CLR_SCL_TH();
            return NACK;
        }
        I2C_Delay_us(1);
    }
    CLR_SCL_TH();
    I2C_Delay_us(1);
    return ACK;
}
/*
    * @name   Read_Byte
    * @brief  I2C读字节
    * @param  ACK_Value->主机回应值
    * @retval 从机返回值
*/
static uint8_t Read_Byte(ACK_enum_t ACK_Value)
{
    uint8_t ucRD_Byte = 0, ucI;
    //接收数据
    //SCL为低电平时，SDA准备数据，接着SCL为高电平，读取SDA数据
    for(ucI = 0;ucI < 8;ucI++)
    {
        CLR_SCL_TH();
        I2C_Delay_us(2);
        SET_SCL_TH();
        ucRD_Byte <<= 1;
        ucRD_Byte |= READ_SDA_TH();
        I2C_Delay_us(2);
    }
    //SCL清零，主机准备应答信号
    CLR_SCL_TH();
    //主机发送应答信号
    if(ACK_Value == ACK)   //ACK继续传输，NACK停止信号
        CLR_SDA_TH();
    else
        SET_SDA_TH();
    I2C_Delay_us(2);
    //拉高时钟线，把应答信号传送出去
    SET_SCL_TH();
    I2C_Delay_us(2);
    CLR_SCL_TH();//继续占用总线
    SET_SDA_TH();//正式释放SDA总线
    I2C_Delay_us(1);
    //返回数据
    return ucRD_Byte;
}
/*
    * @name   I2C_Delay
    * @brief  I2C延时
    * @param  None
    * @retval None
*/
static void I2C_Delay_us(uint8_t ucUs)         //延时微秒
{
    // uint8_t ucI = 0;
    // //通过示波器测量进行校准
    // while(ucUs--)
    // {
    //     for(ucI = 0;ucI < 8;ucI++);
    // }
    DWT_Delay_us(ucUs);
}

