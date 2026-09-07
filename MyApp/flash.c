/* Header */
/**
  ******************************************************************************
  * @file           : flash.c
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
  /* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/

/* Private variables----------------------------------------------------------*/

/* Private function prototypes------------------------------------------------*/
static ubool_t STMFLASH_Write(uint32_t, uint16_t*, uint32_t); //从指定地址开始写入指定长度的数据
static void STMFLASH_Restart(void);                        //软复位
uint8_t STMFLASH_IAP_set(uint16_t iap_data);
/* Public variables-----------------------------------------------------------*/
STMFLASH_t  STMFLASH =
{
    {0},                //uint16_t Buf[STMFLASH_HALFPAGE_SIZE];                 //最大STM32_FlASH_PAGE_SIZE,由于纯的是半字，故容量也为最大STM32_FlASH_PAGE_SIZE/2
    {0xFFFF,0xFFFF},    //uint16_t Data[2];                                     //存取开机启动模式
    FALSE,              //ubool_t ubBLONTreat;                                  //Flash-BL-ON指令需要处理
    FALSE,              //ubool_t ubBLOFFTreat;                                 //Flash-BL-OFF指令需要处理
    STMFLASH_Write,     //ubool_t (*Write)(uint32_t, uint16_t *, uint32_t);     //从指定地址开始写入指定长度的数据
    STMFLASH_Restart,   //void (*Restart)(void);                                //软复位
    STMFLASH_IAP_set
};
/* Private function prototypes------------------------------------------------*/

/*
    * @name   STMFLASH_Read
    * @brief  从指定地址开始读出指定长度的数据
    * @param  ReadAddr:起始地址
    *         pBuffer:数据指针
    *         NumToRead:半字(16位)数
    * @retval TRUE 成功 FALSE 失败
*/
ubool_t STMFLASH_Read(uint32_t ReadAddr, uint16_t* pBuffer, uint16_t NumToRead)
{
    uint16_t i;
    //地址校验
    if((ReadAddr % 2) != 0)
    {
        // Log_printf(TMPry.ubLogFun, "错误：FLASH读出地址必须为2的整数倍！");
        return FALSE;
        //        System.Error_Handler();
    }
    for(i = 0;i < NumToRead;i++)
    {
        pBuffer[i] = *(__IO uint16_t*)ReadAddr; //读取2个字节    
        ReadAddr += 2;//偏移2个字节  
    }
    return TRUE;
}

/*
    * @name   STMFLASH_Write
    * @brief  从指定地址开始写入指定长度的数据
    * @param  WriteAddr :起始地址(起始地址必须与Page页面地址对齐)
    *         pBuffer   :数据指针
    *         NumToWrite:半字数(写入的16位数据的个数)
    * @retval TRUE 成功 FALSE 失败
*/
ubool_t STMFLASH_Write(uint32_t WriteAddr, uint16_t* pBuffer, uint32_t NumToWrite)
{
    uint32_t i;
    uint8_t  Cnt = 0;     //擦除与写入时，错误计数
    uint8_t  Check_Flag;  //写入时校验标志位
    //擦除变量
    uint32_t PageError = 0;
    //页擦除，每次只擦除一页
    FLASH_EraseInitTypeDef FLASH_EraseInit =
    {
        FLASH_TYPEERASE_PAGES,
        FLASH_BANK_1,
        WriteAddr,
        1
    };
    //解锁
    HAL_FLASH_Unlock();
    //写入地址合法校验
    if((WriteAddr < FLASH_BASE) || (WriteAddr > FLASH_BANK1_END))
    {
        // Log_printf(TMPry.ubLogFun, "错误：FLASH写入地址非法！");
        return FALSE;
        //        System.Error_Handler();
    }
    //擦除页数据，并进行校验
    Cnt = 0;
    do
    {
        if((Cnt++) == 10)
        {
            // Log_printf(TMPry.ubLogFun, "错误：页面地址-0x%8x擦除错误达到10次\r\n", WriteAddr);
            return FALSE;
            //            System.Error_Handler();
        }
        HAL_FLASHEx_Erase(&FLASH_EraseInit, &PageError);
        // Log_printf(TMPry.ubLogFun, "PageError = 0x%8x\r\n", PageError);
    } while(PageError != 0xFFFFFFFF);
    //写入页数据，并进行校验
    // Log_printf(TMPry.ubLogFun, "写入%u字节\r\n", NumToWrite * 2);
    do
    {
        //写入数据
        for(i = 0;i < NumToWrite;i++)
        {
            HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, WriteAddr, pBuffer[i]);
            WriteAddr += 2;                                    //地址增加2
        }
        //读出数据
        STMFLASH_Read(WriteAddr - NumToWrite * 2, STMFLASH.Buf, NumToWrite);
        //校验数据
        Check_Flag = TRUE;
        for(i = 0; i < NumToWrite;i++)
        {
            if(pBuffer[i] != STMFLASH.Buf[i])
            {
                Check_Flag = FALSE;
                if((Cnt++) == 10)
                {
                    // Log_printf(TMPry.ubLogFun, "错误：页面地址-0x%8x写入错误达到10次\r\n", WriteAddr);
                    return FALSE;
                    //                    System.Error_Handler();
                }
            }
        }
    } while(Check_Flag != TRUE);
    //上锁
    HAL_FLASH_Lock();
    return TRUE;
}
/*
    * @name   STMFLASH_Restart
    * @brief  软复位
    * @param  None
    * @retval None
*/
void STMFLASH_Restart(void)
{
    uint32_t time = 65535;
    while(time--)
    {
        __NOP();
    }
    __set_FAULTMASK(1);
    NVIC_SystemReset();
}

uint8_t STMFLASH_IAP_set(uint16_t iap_data)
{
    uint16_t pos_ndl[2];
    pos_ndl[0] = iap_data;
    pos_ndl[1] = 0x55;
    if(STMFLASH.Write(flaPARSEC_ADDR, pos_ndl, 2))
        return TRUE;
    else
        return FALSE;
}
/********************************************************
  End Of File
********************************************************/
