/* Header */
/**
  ******************************************************************************
  * @file           : flash.h
  * @brief          : flash
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           
  *                 
  *                 
  ******************************************************************************
  */
/* Header */
#ifndef __Flash_H__
#define __Flash_H__
#include "myapp.h"

//宏定义
//FLASH容量大小(单位为K)
#define STMFLASH_TOTAL_SIZE       (512) 
//页面尺寸  单位字节
#define STMFLASH_PAGE_SIZE         (2048)
#define STMFLASH_HALFPAGE_SIZE     (1024)

#define  flaAPPSEC_ADDR    FLASH_BASE+0x10000U       //APP分区起始地址=基地址（BL分区起始地址）+BL分区大小64k
#define  flaBAKSEC_ADDR    flaAPPSEC_ADDR+0x37800U   //BAK分区起始地址=APP分区起始地址+APP分区大小222k
#define  flaPARSEC_ADDR    flaBAKSEC_ADDR+0x37800U   //PAR分区起始地址=BAK分区起始地址+BAK分区大小222k

#define flaSTARTUP_APP   (0xFFFF)          //正常模式：启动后，跳转到APP,
#define flaSTARTUP_BL    (0xAAAA)          //BL模式：启动后，进入BL，接收数据

//定义枚举类型

//定义结构体类型
typedef struct
{   
    uint16_t Buf[STMFLASH_HALFPAGE_SIZE];               //最大STM32_FlASH_PAGE_SIZE,由于纯的是半字，故容量也为最大STM32_FlASH_PAGE_SIZE/2
    uint16_t Data[2];                                   //存取开机启动模式
    ubool_t ubBLONTreat;                                //Flash-BL-ON指令需要处理
    ubool_t ubBLOFFTreat;                               //Flash-BL-OFF指令需要处理
    ubool_t (*Write)(uint32_t, uint16_t *, uint32_t);   //从指定地址开始写入指定长度的数据
    void (*Restart)(void);                              //软复位
} STMFLASH_t;

/* extern variables-----------------------------------------------------------*/
extern STMFLASH_t  STMFLASH;
/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
