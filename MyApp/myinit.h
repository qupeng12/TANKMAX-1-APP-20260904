#ifndef __MYINIT_H__
#define __MYINIT_H__

//定义结构体类型
typedef struct
{
    void (*Peripheral_Set)(void);
} MyInit_t;

/* extern variables-----------------------------------------------------------*/
extern MyInit_t  MyInit;
void DWT_Delay_us(uint32_t us);
/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
