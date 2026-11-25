#include "myapp.h"

/* Private variables----------------------------------------------------------*/
static void Peripheral_Set(void);

/* Public variables-----------------------------------------------------------*/
MyInit_t MyInit =
{
    Peripheral_Set
};

/* Private function prototypes------------------------------------------------*/
void DWT_Delay_Init(void) {
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void DWT_Delay_us(uint32_t us) {
    uint32_t start = DWT->CYCCNT;
    uint32_t cycles = us * (SystemCoreClock / 1000000);
    while((DWT->CYCCNT - start) < cycles);
}
/*
    * @name   Peripheral_Set
    * @brief  外设设置
    * @param  None
    * @retval None
*/
static void Peripheral_Set()
{
    DWT_Delay_Init();           //初始化DWT_Delay函数
    Timer6.Timer6_Start_IT();   //启动硬件定时器
    HMI.Init();                 //HMI初始化
    TPSensor.Init();            //温压传感器初始化
    Magnetron.Init();           //磁控管初始化
    FlowSensor.Init();          //流量传感器初始化
    LightLed.RGB(0, 0, 255);    //蓝色
    AT24.Init();                //AT24 EEPROM芯片初始化
    HAL_TIM_Base_Start_IT(&htim7);  //启动定时器7中断
    HAL_Delay(100);             //延时100ms
    Buz_Start();                // 响
    HAL_Delay(200);             //延时200ms
    Buz_Stop();                 // 停
    Log_printf(1, "--------Welcome to TANK_MAX APP---------\r\n");
    Log_printf(1, "Reading Log Function Setting Value is:%d\r\n", TMPry.ubLogFun);
    //预加压超时时间,泄压超时时间,温度上限,默认开罐温度,单次加热时间上限
    //泄压过程延时,冷却高水位,冷却低水位,预充清罐次数,加热温度检测功能
    //加热温度检测速率,压力检测功能,压力检测加热参数,压力检测保持参数,冷却温度检测功能
    //冷却温度检测速率,压力传感器零点参数,故障记录总数参数
    Log_printf(TMPry.ubLogFun, "PreCharge TimeOut:%d ,DisCharge TimeOut:%d ,Max Limit Temperature:%d ,Temperature of Reset:%3.3f ,Single Heating Time Limit:%d ,\
                DisCharge Process Delay:%d ,Cooling High Lever:%d ,Cooling Low Lever:%d ,PreCharge For Clean of Times:%d ,Heating Up Check Function:%d ,\
                Heating Up Temp-Rate:%d ,Pressure Check Function:%d ,Pressure Check Up Parameter:%d ,Pressure Check Keep Parameter:%d ,Cooling Check Function:%d ,\
                Cooling Down Temp-Rate:%d ,Pressure Sensor Zero:%2.2f ,Number of Fault Record:%d \
                \r\n",
        CylPreChg.usTimeOut, CylDrain.usTimeOut, Magnetron.usTempMaxLimitPara, TMPry.fDefTempOfResetPara, Magnetron.usHeatTimeLimitPara,
        CylDrain.usTimeDelay, FlowSensor.ucCoolingHL, FlowSensor.ucCoolingLL, CylPreChg.ucTimeClear, Magnetron.ubHeatTempChkFun,
        Magnetron.ucHeatUpRate, Magnetron.ubPressChkFun, Magnetron.ucPressChkHeatUpPara, Magnetron.ucPressChkHeatKeepPara, Magnetron.ubCoolTempChkFun,
        Magnetron.ucCoolDownRate, TPSensor.fPressSensorZeroPara, TMPry.ulTotalNumOfFaultPara
    );
}

/********************************************************
  End Of File
********************************************************/
