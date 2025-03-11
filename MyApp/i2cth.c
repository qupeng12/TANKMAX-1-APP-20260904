/* Header */
/**
  ******************************************************************************
  * @file           : i2cth.c
  * @brief          : i2cth
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           ：使用软件模拟I2C通讯协议用于与温湿度传感器进行通讯
  ******************************************************************************
  **/
/* Header */


/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/

static void Init(void);                     //初始化
static void Start(void);                    //起始信号
static void Stop(void);                     //停止信号
static ACK_enum_t Write_Byte(uint8_t);      //写字节
static uint8_t Read_Byte(ACK_enum_t);       //读字节
static void I2C_Delay_us(uint8_t);          //延时微秒
/* Public variables-----------------------------------------------------------*/
 
I2C_Th_t I2C_Th = 
{
    Init,           //void (*Init)(void);//I2C初始化
    Start,          //void (*Start)(void);//I2C起始信号
    Stop,           //void (*Stop)(void);//I2C停止信号
    Write_Byte,     //ACK_enum_t (*Write_Byte)(uint8_t);//I2C写字节
    Read_Byte       //uint8_t (*Read_Byte)(ACK_enum_t);//I2C读字节
};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   Init
    * @brief  I2C初始化函数
    * @param  None 
    * @retval None      
*/
static void Init(void)
{
    SET_SCL_TH();                    //置为高电平
    SET_SDA_TH();                    //置为高电平    
}


/*
    * @name   Start
    * @brief  I2C起始信号
    * @param  None 
    * @retval None      
*/
static void Start(void)
{
    //SCL为高电平，SDA的下降沿为I2C的起始信号
    //空闲状态
    SET_SDA_TH();
    SET_SCL_TH();
    I2C_Delay_us(1); //稳定信号
    //SDA下降
    CLR_SDA_TH();
    I2C_Delay_us(10);//稳定信号
    //SCL下降（高电平为空闲）
    CLR_SCL_TH();
    I2C_Delay_us(1); //稳定信号
    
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
    //准备
    CLR_SDA_TH();
    SET_SCL_TH();
    I2C_Delay_us(1);
    //置1 SDA
    I2C_Delay_us(10);
    SET_SDA_TH();
}

/*
    * @name   Write_Byte
    * @brief  I2C写字节
    * @param  WR_Byte -<待写入的数据 
    * @retval ACK_enum_t ->从机应答值      
*/
static ACK_enum_t Write_Byte(uint8_t ucWR_Byte)      
{
    uint8_t ucI;
    ACK_enum_t ACK_Respond;
    //SCL为低电平时，SDA准备数据，接着SCL为高电平，读取SDA数据
    //数据按8位传输，高位在前，利用for循环逐个接收
    for(ucI=0;ucI<8;ucI++)
    {
        //SCL清零
        CLR_SCL_TH();
        I2C_Delay_us(1);
        //主机SDA准备数据
        if((ucWR_Byte&BIT7)==BIT7) //BIT7为1000 0000 ，如果WR_Byte的第8位也为1即1xxx xxxx,那么SDA置1，否则置0
        {
            SET_SDA_TH();
        
        }
        else            
        {
            CLR_SDA_TH();
        
        }
        I2C_Delay_us(1);
        
        //SCL置1，传输数据
        SET_SCL_TH();
        I2C_Delay_us(10);
        //准备发送下一比特位
        ucWR_Byte <<=1;         
    
    }
    
    //时钟线置0，为释放SDA做准备
    CLR_SCL_TH();
    //释放SDA，等待从机应答（前提是SCL为低电平）
    SET_SDA_TH();
    I2C_Delay_us(1);
    //时钟线置1，为读取从机的应答做准备
    SET_SCL_TH();
    I2C_Delay_us(10);
    //读取从机的应答信号
    ACK_Respond=(ACK_enum_t)READ_SDA_TH();
    //读取完从机的应答信号后，再次拉低时钟线，继续占用总线（直到发送停止信号），为停止信号做准备
    CLR_SCL_TH();
    I2C_Delay_us(1);
    
    //返回从机的应答信号
    return ACK_Respond;
}

/*
    * @name   Read_Byte
    * @brief  I2C读字节
    * @param  ACK_Value->主机回应值 
    * @retval 从机返回值     
*/
static uint8_t Read_Byte(ACK_enum_t ACK_Value)       
{
    uint8_t ucRD_Byte=0,ucI;
   //接收数据
    //SCL为低电平时，SDA准备数据，接着SCL为高电平，读取SDA数据
    //数据按8位传输，高位在前，利用for循环逐个接收
    for(ucI=0;ucI<8;ucI++)
    {
        //准备接收下一个比特位 (循环7次，数据从最低位一步一步的传到最高位) i=0时没意义，但是i=1后开始移数据就有意义了
        ucRD_Byte <<=1;
        //SCL清零，从机SDA准备数据
        CLR_SCL_TH();
        I2C_Delay_us(10);
        //SCL置高，为获取数据做准备
        SET_SCL_TH();
        I2C_Delay_us(10);
        //正式获取数据（RD_Byte低位为0，通过或操作，SDA为1，那么结果就为1，如果SDA为0，那么结果就为0）[1或任何数为1]
        ucRD_Byte |=READ_SDA_TH();
        
    }
    //SCL清零，主机准备应答信号
    CLR_SCL_TH();
    I2C_Delay_us(1);
    //主机发送应答信号
    if(ACK_Value==ACK)   //ACK继续传输，NACK停止信号
    {
        CLR_SDA_TH();
    
    }
    else
    {
        SET_SDA_TH();
    
    }
    I2C_Delay_us(1);
    //拉高时钟线，把应答信号传送出去
    SET_SCL_TH();
    I2C_Delay_us(10);
    //释放SDA数据线
    //SCL先清零，再释放SDA，防止连续传输数据时，从机错将SDA释放信号当成NACK信号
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
    uint8_t ucI=0;
    //通过示波器测量进行校准
    while(ucUs--)
    {
        for(ucI=0;ucI<8;ucI++);
    
    }

}


/********************************************************
  End Of File
********************************************************/
