#ifndef __AT24_H__
#define __AT24_H__

#include "myapp.h"

//宏定义
#define at24ADDR           ((uint8_t)0xA0)             //AT24C512B芯片地址为0xA0(第一位初始值位0待与读或写命令运算后获得最终地址)
#define at24WRITE_CMD      ((uint8_t)0xFE)             //1111 1110 写指令为低电平，故第1位为0，Write_CMD & NCT175_ADDR（1与任何数等于它本身，0与任何数结果为0）后，便组成写指令的完成的数据
#define at24READ_CMD       ((uint8_t)0x01)             //0000 0001  读指令为高电平，故第1为为1，Read_CMD | NCT175_ADDR(0或任何数等于它本身，1或任何数结果为1)后，便组成读指令的完成数据
//定义枚举类型

//定义结构体类型
typedef struct
{
    void    (*Init)(void);                                     //初始化
    void    (*Write_Byte)(uint16_t, uint8_t);                   //写一个字节，形参1地址，形参2为一个字节的数据
    uint8_t(*Read_Byte)(uint16_t);                            //读取一个字节数据，形参为地址，返回值为一个字节的数据
    void    (*Write_Multi_Bytes)(uint16_t, uint32_t, uint8_t);   //向特定地址写入一定长度数据，形参1起始地址，形参2数据，形参3数据长度
    uint32_t(*Read_Multi_Bytes)(uint16_t, uint8_t);             //从特定地址读取一定长度数据，形参1起始地址，形参2数据长度
    void    (*PWrite_Multi_Bytes)(uint16_t, uint8_t*, uint16_t);  //向特定地址写入特定地址的数据，形参1起始地址，形参2数据的起始地址，形参3数据长度
    void    (*PRead_Multi_Bytes)(uint16_t, uint8_t*, uint16_t);   //从特定地址读取一定长度数据并存入特定地址中，形参1起始地址，形参2存放数据的起始地址，形参3数据长度
    void    (*AT24_Reset)(uint8_t data_init_data);                   //复位
}AT24_t;

/* extern variables-----------------------------------------------------------*/

extern AT24_t AT24;
/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
