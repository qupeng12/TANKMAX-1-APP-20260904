#include "myapp.h"

/* Private variables----------------------------------------------------------*/
static void CoolingOn(void);                        //打开罐盖冷却电机
static void CoolingOff(void);                       //关闭罐盖冷却电机
/* Public variables-----------------------------------------------------------*/
FanCooling_t  FanCooling =
{
    CoolingOn,  //void (*CoolingOn)(void);            //打开罐盖冷却电机
    CoolingOff  //void (*CoolingOff)(void);           //关闭罐盖冷却电机
};

/*
    * @name   CoolingOn
    * @brief  打开罐盖冷却电机  PF0
    * @param  None
    * @retval None
*/
static void CoolingOn(void)
{
    COM_COOLING_ON();
}

/*
    * @name   CoolingOff
    * @brief  关闭罐盖冷却电机  PF0
    * @param  None
    * @retval None
*/
static void CoolingOff(void)
{
    COM_COOLING_OFF();
}
/********************************************************
  End Of File
********************************************************/
