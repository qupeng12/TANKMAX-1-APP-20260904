/* Header */
/**
  ******************************************************************************
  * @file           : magnetron.c
  * @brief          : magnetron
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制磁控管
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static void Init(void);                     //初始化
static void ChangeVol(uint16_t);            //修改电压
static void UpdatePower(uint16_t);          //更新当前功率
static void HeatOn(void);                   //加热
static void HeatPause(void);                //暂停加热
static void HeatOff(void);                  //停止加热
/* Public variables-----------------------------------------------------------*/

Magnetron_t  Magnetron = 
{
    0,                      //uint8_t  ucHType;                   //0-标准模式；1-爬坡模式；2-功率模式
    0,                      //uint16_t usHSec;                    //爬坡时间单位秒最大3660秒
    20,                     //uint8_t ucHPara;                    //加热修正系数
    0,                      //uint16_t usHTime;                   //加热计算次数
    0,                      //uint16_t usCTime;                   //Cooling Time 冷却次数
    6,                      //uint8_t ucMRun;                     //0-停止 1-加热 2-暂停 （默认值为0-1-2以外的数值）
    FALSE,                  //ubool_t ubHRun;                     //Holding Run在加热指令运行下是否已经进入保温阶段
    FALSE,                  //ubool_t ubEnFlag;                   //可持续加热标志,用于多段加热的时候给 加热时间限制 清零的标志
    0,                      //uint8_t ucTimeOfSpeedUp;            //启动加速阶段运行次数
    0,                      //uint16_t usTarTemp;                 //目标温度
    0.0f,                   //float fCurTemp;                     //当前温度
    0.0f,                   //float fCurPress;                    //当前罐内压力
    0.0f,                   //float fMagPower;                    //当前磁控管功率
    0,                      //uint8_t ucMagPower_HH;              //微波功率*100后最高字节数据
    0,                      //uint8_t ucMagPower_H;               //微波功率*100后次高字节数据
    0,                      //uint8_t ucMagPower_L;               //微波功率*100后次低字节数据
    0,                      //uint8_t ucMagPower_LL;              //微波功率*100后最低字节数据
    0,                      //uint8_t ucTarTemp_H;                //目标温度*100后高字节数据
    0,                      //uint8_t ucTarTemp_L;                //目标温度*100后低字节数据
    0,                      //uint32_t ulMagWorkCurTime;          //本次磁控管工作时间
    0,                      //uint32_t ulMagWorkTotalTime;        //总共磁控管工作时间
    0,                      //uint8_t ucMagWorkTotalTime_HH;      //磁控管总工工作时间 最高位
    0,                      //uint8_t ucMagWorkTotalTime_H;       //磁控管总工工作时间 次高位
    0,                      //uint8_t ucMagWorkTotalTime_L;       //磁控管总工工作时间 次低位
    0,                      //uint8_t ucMagWorkTotalTime_LL;      //磁控管总工工作时间 最低位
    180,                    //uint16_t usHeatTimeLimitPara;       //单次加热时间限制（默认180分钟，单位min）
    300,                    //uint16_t usTempMaxLimitPara;        //最大加热温度极限
    FALSE,                  //ubool_t ubMagWorkCurTimeTreat;      //本次磁控管加热时间指令 需要处理
    FALSE,                  //ubool_t ubMagWorkTotalTimeTreat;    //总磁控管加热时间指令 需要处理
    FALSE,                  //ubool_t ubHeatTimeLimitTreat;       //单次加热时间限制设定指令 需要处理
    FALSE,                  //ubool_t ubTempUpErr;                //unsigned char Temperature Up Err 温升异常
    0.0f,                   //float   fLastTempPrs;               //float Last Temperature Process 上次测量温度值
    FALSE,                  //ubool_t ubTempDownErr;              //unsigned char Temperature Down Err  冷却速率异常
    0.0f,                   //float   fHeatingLastPressPrs;       //float heating last pressure Process 升温阶段最一次检测到的压力值
    0.0f,                   //float   fPreChgLastPressPrs;        //float precharge last pressure Process 预加压完成后延时一段时间的压力值
    FALSE,                  //ubool_t ubPressUpErr;               //unsigned char Pressure Increasing Err 压升异常
    FALSE,                  //ubool_t ubHeatOnTreat;              //开始加热指令需要处理
    FALSE,                  //ubool_t ubHeatOffTreat;             //停止加热指令需要处理
    FALSE,                  //ubool_t ubHeatPauseTreat;           //暂停加热指令需要处理
    FALSE,                  //ubool_t ubTempMaxLimitTreat;        //最高加热温度限制设定指令 需要处理
    FALSE,                  //ubool_t ubTempMaxLimitErrTreat;     //最高温度超限故障  需要处理
    TRUE,                   //ubool_t ubHeatTempChkFun;           //升温检测功能
    1,                      //uint8_t ucHeatUpRate;               //升温速率值，实际值*100取整
    TRUE,                   //ubool_t ubPressChkFun;              //压力检测功能
    10,                     //uint8_t ucPressChkHeatUpPara;       //升温阶段压力参数，0.1MPa实际值*100取整后10
    50,                     //uint8_t ucPressChkHeatKeepPara;     //保温阶段压力参数，0.5MPa实际值*100取整后50
    TRUE,                   //ubool_t ubCoolTempChkFun;           //冷却检测功能
    10,                     //uint8_t ucCoolDownRate;             //冷却速率值，0.1C/min实际值*100取整后为10
    FALSE,                  //ubool_t ubHeatTempChkFunTreat;      //升温检测功能设置及参数设定 需要处理
    FALSE,                  //ubool_t ubPressChkFunTreat;         //压力检测功能设置及参数设定 需要处理
    FALSE,                  //ubool_t ubCoolTempChkFunTreat;      //冷却检测功能设置及参数设定 需要处理
    Init,                   //void (*Init)(void);                 //初始化
    ChangeVol,              //void (*ChangeVol)(uint16_t);        //修改电压
    UpdatePower,            //void (*UpdatePower)(uint16_t);      //更新当前功率
    HeatOn,                 //void (*HeatOn)(void);               //开始加热
    HeatPause,              //void (*HeatPause)(void);            //暂停加热
    HeatOff                 //void (*HeatOff)(void);              //停止加热
};

Pid_t Pid=
{
    0,                                                 //Pid.Sv
    0.0f,                                              //Pid.Pv
    16.779f,                                           //Pid.Kp比例项系数 3000-2000-1000-500-250-125-75-45(Tc=89.5衰减曲线法PI控制：Kp=1.2*45=54 Ti=0.5Tc=44.75)-45(Tc=89.5衰减曲线法PID控制：Kp=0.8*45=36 Ti=0.3Tc=28.65 Td=0.1Tc=8.95)
    0.0f,                                              //Pid.Ki比例项系数40-45-50-55-60-65 （Tc=84 临界比例法PI控制：Kp=0.45*65=29.25 Ti=0.85*84=71.4 临界比例法PID控制：Kp=0.6*65=39 Ti=0.5*84=42  Td=0.125*84=10.5）
                                                       //50-40-42-44-46-48-50-52-54-56-58-60-62-64-66-65（Tc=95 临界比例法PI控制：Kp=0.45*65=29.25 Ti=0.85*95=80.75 )
                                                       //30-30.3-34.5-39-43.5-39-40.95-42.9（Tc=166 临界比例法PI控制：Kp=0.45*42.9=19.3 Ti=0.85*166=141.1 )
                                                       //30-39-40.95-42.9-44.85-43.875（Tc=164 临界比例法PI控制：Kp=0.45*43.875=19.74 Ti=0.85*164=139.4 )
    1.0f,                                              //Pid.T 
    178.5f,                                           //Pid.Ti (160.31-162.31-178.5(tc210) -172.0 )

    0.0f,                                               //Pid.SEk
    460.0f,                                             //Pid.Ka
    50.0f,                                              //Pid.Kb
    2.0f,                                               //Pid.Kc
    0,                                                  //Pid.Kd
    
    0,                                                  //Pid.Pout
    0,                                                  //Pid.Iout

    0,                                                  //Pid.Rout
    
    0.0f,                                               //Pid.TmpRou
    0.0f                                                //Pid.Tmp
};
/* Private function prototypes------------------------------------------------*/      

/*
    * @name   Init
    * @brief  初始化
    * @param  None 
    * @retval None      
*/
static void Init(void)
{
    //启动通用定时器3(TIM3_CH4)
    HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_4);

}

/*
    * @name   ChangeVol
    * @brief  修改磁控管的输入模拟电压
    * @param  usVol输入电压（放大1000倍，输入范围>=0 和<3600 即最大3.6v）
    * @retval None      
    * @note 仅用于调试
*/
static void ChangeVol(uint16_t usVol)
{
    if((usVol+magVC)<= magVMAX)
//        TIM3->CCR4=(uint16_t)(1000*(usVol)/5000);  //直接操作寄存器
    __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4 ,(uint16_t)(1000*(usVol+magVC)/5000));//设置TIM3通道4的比较值,加上电压补偿参数
    else
    __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4 ,(uint16_t)(1000*(magVMAX)/5000));//设置TIM3通道4的比较值,以 实际  最大电压输出
}

/*
    * @name   UpdatePower
    * @brief  更新磁控管当前功率
    * @param  usVol输入电压（放大1000倍，输入范围>=0 和<3600 即最大3.6v）
    * @retval None      
*/
static void UpdatePower(uint16_t usVol)
{
    uint32_t ulTmpMagPower=0;
    //更新磁控管功率时，需要减电压补偿值去计算功率值（上传上位机显示）
    usVol=usVol-magVC;
    
//        Log_printf(TMPry.ubLogFun,"usVol=%d\r\n",usVol);
        if(usVol==0)
            Magnetron.fMagPower=0.0f;
        else if(usVol>0&&usVol<=800)
            Magnetron.fMagPower=usVol/400.0f;//usVol/800*2;
        else if(usVol>800&&usVol<=1200)
            Magnetron.fMagPower=(usVol-800.0f)*288.0f/400.0f+2.0f;//(usVol-800)/(1200-800)*(290-2)+2;
        else if(usVol>1200&&usVol<=1300)
            Magnetron.fMagPower=(usVol-1200.0f)/2.0f+290.0f;//(usVol-1200)/(1300-1200)*(340-290)+290;
        else if(usVol>1300&&usVol<=1400)
            Magnetron.fMagPower=(usVol-1300.0f)/5.0f+340.0f;//(usVol-1300)/(1400-1300)*(360-340)+340;
        else if(usVol>1400&&usVol<=1500)
            Magnetron.fMagPower=(usVol-1400.0f)/10.0f+360.0f;//(usVol-1400)/(1500-1400)*(370-360)+360;
        else if(usVol>1500&&usVol<=1600)
            Magnetron.fMagPower=(usVol-1500.0f)*3.0f/10.0f+370.0f;//(usVol-1500)/(1600-1500)*(400-370)+370;
        else if(usVol>1600&&usVol<=1700)
            Magnetron.fMagPower=(usVol-1600.0f)*2.0f/5.0f+400.0f;//(usVol-1600)/(1700-1600)*(440-400)+400;
        else if(usVol>1700&&usVol<=1800)
            Magnetron.fMagPower=(usVol-1700.0f)*2.0f/5.0f+440.0f;//(usVol-1700)/(1800-1700)*(480-440)+440;
        else if(usVol>1800&&usVol<=1900)
            Magnetron.fMagPower=480.0f;
        else if(usVol>1900&&usVol<=2000)
            Magnetron.fMagPower=(usVol-1900.0f)*2.0f/5.0f+480.0f;//(usVol-1900)/(2000-1900)*(520-480)+480;
        else if(usVol>2000&&usVol<=2100)
            Magnetron.fMagPower=(usVol-2000.0f)*3.0f/10.0f+520.0f;//(usVol-2000)/(2100-2000)*(550-520)+520;
        else if(usVol>2100&&usVol<=2200)
            Magnetron.fMagPower=(usVol-2100.0f)*3.0f/10.0f+550.0f;//(usVol-2100)/(2200-2100)*(580-550)+550;
        else if(usVol>2200&&usVol<=2300)
            Magnetron.fMagPower=(usVol-2200.0f)*2.0f/5.0f+580.0f;//(usVol-2200)/(2300-2200)*(620-580)+580;
        else if(usVol>2300&&usVol<=2400)
            Magnetron.fMagPower=(usVol-2300.0f)*2.0f/5.0f+620.0f;//(usVol-2300)/(2400-2300)*(660-620)+620;
        else if(usVol>2400&&usVol<=2500)
            Magnetron.fMagPower=(usVol-2400.0f)*3.0f/5.0f+660.0f;//(usVol-2400)/(2500-2400)*(720-660)+660;
        else if(usVol>2500&&usVol<=2600)
            Magnetron.fMagPower=(usVol-2500.0f)*2.0f/5.0f+720.0f;//(usVol-2500)/(2600-2500)*(760-720)+720;
        else if(usVol>2600&&usVol<=2700)
            Magnetron.fMagPower=(usVol-2600.0f)*7.0f/10.0f+760.0f;//(usVol-2600)/(2700-2600)*(830-760)+760;
        else if(usVol>2700&&usVol<=2800)
            Magnetron.fMagPower=(usVol-2700.0f)*3.0f/10.0f+830.0f;//(usVol-2700)/(2800-2700)*(860-830)+830;
        else if(usVol>2800&&usVol<=2900)
            Magnetron.fMagPower=(usVol-2800.0f)/2.0f+860.0f;//(usVol-2800)/(2900-2800)*(910-860)+860;
        else if(usVol>2900&&usVol<=3000)
            Magnetron.fMagPower=(usVol-2900.0f)*3.0f/5.0f+910.0f;//(usVol-2900)/(3000-2900)*(970-910)+910;
        else if(usVol>3000&&usVol<=3100)
            Magnetron.fMagPower=(usVol-3000.0f)*9.0f/10.0f+970.0f;//(usVol-3000)/(3100-3000)*(1060-970)+970;
        else if(usVol>3100&&usVol<=3200)
            Magnetron.fMagPower=(usVol-3100.0f)*7.0f/10.0f+1060.0f;//(usVol-3100)/(3200-3100)*(1130-1060)+1060;
        else if(usVol>3200&&usVol<=3300)
            Magnetron.fMagPower=(usVol-3200.0f)*2.0f/5.0f+1130.0f;//(usVol-3200)/(3300-3200)*(1170-1130)+1130;
        else if(usVol>3300&&usVol<=3400)
            Magnetron.fMagPower=(usVol-3300.0f)*9.0f/10.0f+1170.0f;//(usVol-3300)/(3400-3300)*(1260-1170)+1170;
        else if(usVol>3400&&usVol<=3500)
            Magnetron.fMagPower=(usVol-3400.0f)*6.0f/5.0f+1260.0f;//(usVol-3400)/(3500-3400)*(1380-1260)+1260; 
        else if(usVol>3500&&usVol<=3600)
            Magnetron.fMagPower=(usVol-3500.0f)*3.0f/2.0f+1380.0f;//(usVol-3500)/(3600-3500)*(1530-1380)+1380; 
        else if(usVol>3600&&usVol<=3700)
            Magnetron.fMagPower=(usVol-3600.0f)*14.0f/5.0f+1530.0f;//(usVol-3600)/(3700-3600)*(1660-1380)+1530;
        else if(usVol>3700&&usVol<=3800)
            Magnetron.fMagPower=(usVol-3700.0f)*7.0f/5.0f+1660.0f;//(usVol-3700)/(3800-3700)*(1800-1660)+1660;
        else if(usVol>3800&&usVol<=3900)
            Magnetron.fMagPower=(usVol-3800.0f)*6.0f/5.0f+1800.0f;//(usVol-3800)/(3900-3800)*(1920-1800)+1800;
        else if(usVol>3900&&usVol<=4000)
            Magnetron.fMagPower=(usVol-3900.0f)+1920.0f;//(usVol-3900)/(4000-3900)*(2020-1920)+1920;
        else if(usVol>4000)
            Magnetron.fMagPower=2020.0f;
        
         ulTmpMagPower=(uint32_t)(Magnetron.fMagPower*100);
        //提取数据
          Magnetron.ucMagPower_HH=(uint8_t)(   (  ulTmpMagPower &0xFF000000  )>>24  );
          Magnetron.ucMagPower_H= (uint8_t)(   (  ulTmpMagPower &0x00FF0000  )>>16  );
          Magnetron.ucMagPower_L= (uint8_t)(   (  ulTmpMagPower &0x0000FF00  )>>8   );
          Magnetron.ucMagPower_LL=(uint8_t)    (  ulTmpMagPower &0x000000FF  )       ;
        //提取目标温度
          Magnetron.ucTarTemp_H=(uint8_t)( Magnetron.usTarTemp >>8 );
          Magnetron.ucTarTemp_L=(uint8_t)( Magnetron.usTarTemp &0x00FF );
        
//        Log_printf(TMPry.ubLogFun,"%4.1f\r\n",Magnetron.fMagPower);
}
/*
    * @name   UpdateKa
    * @brief  更新Ka参数
    * @param  usSv 目标温度,ucMt跳跃等级
    * @retval None      
*/
static void UpdateKa(uint16_t usSv,uint8_t ucMt)
{
    //根据跳跃等级，修改目标温度值
    usSv=usSv+ucMt*10;
    
//    if(usSv>0 && usSv<20) //区间段待补充---------2023.09.20
//    {
//        Pid.Ka=220;
//        Pid.Kb=50;
//        Pid.Kc=10;    
//    }
//    else if(usSv>=20 && usSv<30)//(usSv-20)*(240-230)/(30-20)+230.0f;
//    {
//        Pid.Ka=(usSv-20)*1.0f+230.0f;
//        Pid.Kb=50;
//        Pid.Kc=10;    
//    }
    if(usSv>0 && usSv<40)//(usSv-30)*(200-190)/(40-30)+190.0f;
    {
        Pid.Ka=190.0f;//(usSv-30)*1.0f+190.0f;
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=40 && usSv<50)//(usSv-40)*(210-200)/(50-40)+200.0f; 稳定180  (最小限幅度改120)
    {
        Pid.Ka=(usSv-40)*1.0f+175.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=50 && usSv<60)//(usSv-50)*(220-210)/(60-50)+210.0f; 稳定190  (最小限幅度改120)
    {
        Pid.Ka=(usSv-50)*1.0f+185.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=60 && usSv<70)//(usSv-60)*(250-230)/(70-60)+230.0f; 稳定190  (最小限幅度改120)
    {
        Pid.Ka=(usSv-60)*2.0f+205.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=70 && usSv<80)//(usSv-70)*(275-250)/(80-70)+250.0f;  稳定200 (最小限幅度改120)
    {
        Pid.Ka=(usSv-70)*2.5f+225.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=80 && usSv<90)//(usSv-80)*(290-275)/(90-80)+275.0f;  稳定255
    {
        Pid.Ka=(usSv-80)*1.5f+250.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if(usSv>=90 && usSv<100)//(usSv-90)*(340-290)/(100-90)+290.0f;  稳定260
    { 
        Pid.Ka=(usSv-90)*5.0f+265.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=100 && usSv<110)//(usSv-100)*(370-340)/(110-100)+340.0f;  稳定275
    {
        Pid.Ka=(usSv-100)*3.0f+315.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=110 && usSv<120)//(usSv-110)*(400-370)/(120-110)+370.0f;  稳定310
    {
        Pid.Ka=(usSv-110)*3.0f+345.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=120 && usSv<130)//(usSv-120)*(435-400)/(130-120)+400.0f;  稳定350
    {
        Pid.Ka=(usSv-120)*3.5f+375.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=130 && usSv<140)//(usSv-130)*(465-435)/(140-130)+435.0f; 稳定385
    {
        Pid.Ka=(usSv-130)*3.0f+410.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if(usSv>=140 && usSv<150)//(usSv-140)*(500-465)/(150-140)+465.0f; 稳定430
    {
        Pid.Ka=(usSv-140)*3.5f+440.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;    
    }
    else if (usSv>=150 && usSv<160)//(usSv-150)*(530-500)/(160-150)+500.0f; 稳定：485
    {
        Pid.Ka=(usSv-150)*3.0f+475.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if (usSv>=160 && usSv<170)//(usSv-160)*(570-530)/(170-160)+530.0f;  稳定500
    {
        Pid.Ka=(usSv-160)*4.0f+505.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if (usSv>=170 && usSv<180)//(usSv-170)*(585-570)/(180-170)+570.0f;  稳定520
    {
        Pid.Ka=(usSv-170)*1.5f+545.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if (usSv>=180 && usSv<190)//(usSv-180)*(620-585)/(190-180)+585.0f; 稳定535
    {
        Pid.Ka=(usSv-180)*3.5f+560.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }

    else if (usSv>=190 && usSv<200)//(usSv-190)*(635-620)/(200-190)+620.0f;  稳定570
    {
        Pid.Ka=(usSv-190)*1.5f+595.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }

    else if (usSv>=200 && usSv<210)//(usSv-200)*(650-635)/(210-200)+635.0f; 稳定590
    {
        Pid.Ka=(usSv-200)*1.5f+610.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if (usSv>=210 && usSv<220)//(usSv-210)*(675-660)/(220-210)+660.0f;  稳定630
    {
        Pid.Ka=(usSv-210)*1.5f+635.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }

    else if (usSv>=220 && usSv<230)//(usSv-220)*(690-675)/(230-220)+675.0f;  稳定 650
    {
        Pid.Ka=(usSv-220)*1.5f+650.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if (usSv>=230 && usSv<240)//(usSv-230)*(695-690)/(240-230)+690.0f; 稳定 660
    {
        Pid.Ka=(usSv-230)*0.5f+665.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if (usSv>=240 && usSv<250)//(usSv-240)*(700-695)/(250-240)+695.0f; 稳定665()
    {
        Pid.Ka=(usSv-240)*0.5f+670.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }

    else if (usSv>=250 && usSv<260)//(usSv-250)*(715-710)/(260-250)+710.0f;  稳定685
    {
        Pid.Ka=(usSv-250)*0.5f+685.0f; //-25
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if (usSv>=260 && usSv<270)//(usSv-260)*(720-715)/(270-260)+715.0f; 稳定700
    {
        Pid.Ka=(usSv-260)*0.5f+700.0f; //-15
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if (usSv>=270 && usSv<280)//(usSv-270)*(720-720)/(280-270)+715.0f;
    {
        Pid.Ka=720.0f;
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    else if (usSv>=280)
    {
        Pid.Ka=720.0f;
//        Pid.Kb=50;
//        Pid.Kc=2;
    }
    
    
    //最后修正一下加热系数
    if(Magnetron.ucHPara <20)
        Pid.Ka=Pid.Ka-(20-Magnetron.ucHPara);
    else if(Magnetron.ucHPara >=20 && Magnetron.ucHPara <=40)
        Pid.Ka=Pid.Ka+(Magnetron.ucHPara-20);
        
        

}
/*
    * @name   PressureChk
    * @brief  Presure Check压力检测
    * @param  上次压力 fLastPressValue ,当前压力fCurPressValue,ubUp
    * @retval None      
*/
static void PressureChk(float fLastPressValue,float fCurPressValue,ubool_t ubUp)
{
    //升温阶段
    if(ubUp)
    {
        //如果  当前压力-上次压力  <0  且 上次压力-当前压力 > Magnetron.ucPressChkHeatUpPara=10(0.1 MPa*100)
        if(fCurPressValue - fLastPressValue < 0 && (uint8_t)((fLastPressValue-fCurPressValue)*100) > Magnetron.ucPressChkHeatUpPara)
            Magnetron.ubPressUpErr=TRUE;
        else
            Magnetron.ubPressUpErr=FALSE;

    }
    //保温阶段
    else
    {
        if(fCurPressValue - fLastPressValue < 0 && (uint8_t)((fLastPressValue-fCurPressValue)*100) > Magnetron.ucPressChkHeatKeepPara)             //如果  当前压力-上次压力  <0  且 上次压力-当前压力 > Magnetron.ucPressChkHeatKeepPara=50(0.5 MPa*100)
                Magnetron.ubPressUpErr=TRUE;
        else 
                Magnetron.ubPressUpErr=FALSE;
    }

}

/*
    * @name   TempUpChk(一分钟检查一次)
    * @brief  Temperature Up Check温升速率检测
    * @param  fLastTempValue 上次温度,fCurTempValue当前温度
    * @retval None      
*/
static void TempUpChk(float fLastTempValue,float fCurTempValue)
{
    if((uint16_t)fCurTempValue >0 && (uint16_t)fCurTempValue<=100)
    {
        if(  (uint16_t)((fCurTempValue-fLastTempValue)*100) < (uint8_t)(Magnetron.ucHeatUpRate/2)  ) // 温升速率 Magnetron.ucHeatUpRate=10 (0.05度/60秒)
            Magnetron.ubTempUpErr=TRUE;
    
    }
    else if((uint16_t)fCurTempValue>100 && (uint16_t)fCurTempValue<=150)
    {
        if( (uint16_t)((fCurTempValue-fLastTempValue)*100) < Magnetron.ucHeatUpRate) // 温升速率  Magnetron.ucHeatUpRate=10  0.1度/60秒
            Magnetron.ubTempUpErr=TRUE;
    
    }
    else if((uint16_t)fCurTempValue>150 && (uint16_t)fCurTempValue<=200)
    {
        if( (uint16_t)((fCurTempValue-fLastTempValue)*100) <  Magnetron.ucHeatUpRate)  // 温升速率 Magnetron.ucHeatUpRate=10  0.1度/60秒
            Magnetron.ubTempUpErr=TRUE;
    
    }
    else if((uint16_t)fCurTempValue>200 && (uint16_t)fCurTempValue<=250)
    {
        if( (uint16_t)((fCurTempValue-fLastTempValue)*100) < (uint8_t)(Magnetron.ucHeatUpRate/2) )  // 温升速率 Magnetron.ucHeatUpRate=10  0.05度/60秒
            Magnetron.ubTempUpErr=TRUE;
    
    }
    else if((uint16_t)fCurTempValue>250 && (uint16_t)fCurTempValue<=260)
    {
        if( (uint16_t)((fCurTempValue-fLastTempValue)*100) < (uint8_t)(Magnetron.ucHeatUpRate/2) ) // 温升速率 Magnetron.ucHeatUpRate=10 0.05 度/60秒
            Magnetron.ubTempUpErr=TRUE;
    
    
    }
    else
    {
        Magnetron.ubTempUpErr=FALSE;                            //温度大于260后，不在检查温升速率
    }

    //当温度大于260后，不再检测温升



}

/*
    * @name   TempDownChk
    * @brief  Temperature Down Check冷却速率检测
    * @param  fLastTempValue 上次温度,fCurTempValue当前温度
    * @retval None      
*/
static void TempDownChk(float fLastTempValue,float fCurTempValue)
{
    if((uint16_t)fCurTempValue>0 && (uint16_t)fCurTempValue<=(uint16_t)TMPry.fDefTempOfResetPara)//如果小于默认复位开罐温度时，不检测冷却速率
    {
        //强制对冷却速率异常标志清零
        Magnetron.ubTempDownErr=FALSE;
    
    }
    else if((uint16_t)fCurTempValue>(uint16_t)TMPry.fDefTempOfResetPara && (uint16_t)fCurTempValue<=150) //默认开罐 <当前温度<=150 时，冷却速率要Magnetron.ucCoolDownRate=10 > 0.05度/分钟，否则报错
    {
        if( (uint16_t)((fLastTempValue-fCurTempValue)*100 ) < (uint8_t)(Magnetron.ucCoolDownRate/2)  )
            Magnetron.ubTempDownErr=TRUE;
    
    }
    else if((uint16_t)fCurTempValue >150)                               //150<当前温度,冷却速率要Magnetron.ucCoolDownRate=10  > 0.1度/分钟，否则报错
    {
        if( (uint16_t)( (fLastTempValue-fCurTempValue)*100) < Magnetron.ucCoolDownRate  )
            Magnetron.ubTempDownErr=TRUE;
    
    }


}
/*
    * @name   HeatOn
    * @brief  加热
    * @param  target->加热的目标温度，实际温度的10倍
    * @retval None       19.74  139.4
    *序列       Sv         Kp          Ki                 Ka            Kb          Kc           Ka'            升温时间S           超调量
    *00         30
    *01         40
    *02         50
    *03         60
    *04         70
    *05         80
    *06         90
    *07         100
    *08         110
    *09         120
    *10         130
    *11         140
    *12         150         16.779(0.850)160.31(1.150)    460           50           3          420                 4.51              0.9度
    *13         160         16.779(0.850)160.31(1.150)    495           50           3          455                 4.51              0.9度
    *14         170         16.779(0.850)160.31(1.150)    515           50           3          480                 5.15              0.5度
    *15         180         16.779(0.850)160.31(1.150)    535           50           3          515                 5.47              0.6度
    *16         190         16.779(0.850)160.31(1.150)    570           50           3          540                 6.5               0.7度
    *17         200         16.779(0.850)160.31(1.150)    575           50           3          567                 8.5               0.5度
    *18         210         16.779(0.850)160.31(1.150)    600           50           3          598                 9.17              0.3度
    *19         220         16.779(0.850)160.31(1.150)    615           50           3          614(590)            9.5               0.7度
    *20         230         16.779(0.850)160.31(1.150)    630           50           3          627                 10.3              0.8度
    *21         240         16.779(0.850)160.31(1.150)    660(645)      50           3          643                 000               0.0度
    *22         250         16.779(0.850)160.31(1.150)    675(660)      50           2          657                 13.0              0.8度
    *23         260         16.779(0.850)160.31(1.150)    695(675)      50           1          673                 15.1              0.8度
    *24         270         16.779(0.850)160.31(1.150)    705(685)      50           1          683                 16.8              1.0度
    *25         280         16.779(0.850)160.31(1.150)    715(695)      50           1          xxx                 xxxx              1.2度
*/
static void HeatOn(void)
{
    
    //PID计算过程中使用的局部变量
    float fEk=0.0f;
    float fEp=0.0f;

    //如果加热模式为0标准模式(0-标准模式；1-爬坡模式；2-功率模式)
    if(Magnetron.ucHType==0)
    {
        Pid.Sv=Magnetron.usTarTemp;                      //赋值
        Pid.Pv=Magnetron.fCurTemp;                       //赋值
    }
    //如果加热模式为1爬坡模式(0-标准模式；1-爬坡模式；2-功率模式)
    else if(Magnetron.ucHType==1)
    {
        //Pid.Sv=Magnetron.usTarTemp;                    //赋值
        Pid.Pv=Magnetron.fCurTemp;                       //赋值
        //每加热次数达到30次后，调整一次目标值（包括第一次）Pid.Sv
        if((Magnetron.usHTime % 30)==0)
        {
            if((Magnetron.usHSec-Magnetron.usHTime)<=300)                            //如果加热时长距离终点小于5分钟（300秒）
            {
                //PID的目标温度就应该等于设定的目标问题
                Pid.Sv=Magnetron.usTarTemp;
            }
            else                                                                //否则PID的目标温度就应该按计算所得进行赋值
            {
                //如果实际温度小于90时，每30次在当前温度基础上增加15度
                if(Pid.Pv<90)                   
                {
                    Pid.Sv=(uint16_t)(Pid.Pv+15);
                }
                //如果实际温度大于或等于90度，每次调整按计算所得
                else                              
                {
                    //提前5分钟；保证分母是非零数，Sv通过计算所得
                    if((Magnetron.usHSec-300) > Magnetron.usHTime)
                        Pid.Sv=(uint16_t)(Pid.Pv+ ((Magnetron.usTarTemp-Pid.Pv)*30)/(Magnetron.usHSec-300-Magnetron.usHTime) );
                    //补漏
                    else
                    {
                        //把加热指令的目标值直接赋值给Sv
                        Pid.Sv=Magnetron.usTarTemp;
                    }
                }
            
                //限制
                if(Pid.Sv>Magnetron.usTarTemp)
                    Pid.Sv=Magnetron.usTarTemp;
            }
        }
           
    }
    else
    {
        Pid.Sv=Magnetron.usTarTemp;                       //赋值
        Pid.Pv=Magnetron.fCurTemp;                       //赋值
    }

    //是否进入保温阶段(只要有一次，保温标志置TRUE)
    if((uint16_t)Magnetron.fCurTemp >= Magnetron.usTarTemp)
        Magnetron.ubHRun=TRUE; 
    
    fEk=Pid.Sv-Pid.Pv;                               //计算目标值与当前测量的差
    //通过目标值计算Ka,根据跳跃等级参数Pid.Kd动态调整Ka
    
    UpdateKa(Pid.Sv,Pid.Kd);
    
    //输出比例项目
    Pid.Pout=(int)(Pid.Kp*fEk);
    
    
    //积分部分计算准备
    Pid.Ki=(Pid.Kp*Pid.T)/Pid.Ti;                   //通过积分时间系数计算出积分项系数
    //累计误差限制
    if((int)((Pid.SEk+fEk)*Pid.Ki)<Pid.Ka) 
     Pid.SEk+=fEk;
    //积分退饱和
    if (fabs(fEk)<=Pid.Kc)
        fEp=1.0f;
    else if(fabs(fEk)> Pid.Kc && fabs(fEk) <= Pid.Kb+Pid.Kc)
        fEp=1.0f-(fabs(fEk)-Pid.Kc)/Pid.Kb;
    else if ( fabs(fEk) > Pid.Kb+Pid.Kc)
        fEp=0.0f;   
    
    //输出积分项
    Pid.Iout=(int)(Pid.Ki*fEp*Pid.SEk);
    Pid.Tmp= Pid.SEk;
    Pid.TmpRout= fEp;

   
    //输出总和
    Pid.Rout=Pid.Pout+Pid.Iout;

    //总输出限制处理
    
    if(Pid.Rout <magTLL )
    {
        Pid.Rout=magTLL;
    }
    else if(Pid.Rout > magTHL)
    {
        Pid.Rout=magTHL;

    }
//    //启动加速段
//    if (Magnetron.ucTimeOfSpeedUp <= magSUR)
//    {
//        Pid.Rout=(magTHL-magTLL)*Magnetron.ucTimeOfSpeedUp/magSUR+magTLL;
//        Magnetron.ucTimeOfSpeedUp++;
//    }

//    Log_printf(TMPry.ubLogFun,"HTime:%d***HSec:%d***SV:%d***PV:%3.3f***Rout:%d***Pout:%d***Iout:%d***Ki:%3.3f***fEp%1.2f***SEk:%3.3f***Ka:%3.3f***Kd:%d\r\n",Magnetron.usHTime,Magnetron.usHSec,Pid.Sv,Pid.Pv,Pid.Rout,Pid.Pout,Pid.Iout,Pid.Ki,fEp,Pid.SEk,Pid.Ka,Pid.Kd);

//    Pid.Rout=720;

    //输出计算后的模拟电压(直接修改模拟电压，未使用ChangeVol)
     __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4 ,Pid.Rout);
    //通过电压转换成功率
    UpdatePower(Pid.Rout*5);
    
    /*************************升温阶段-开始-（保温阶段排除）****************************************************/
    if(!Magnetron.ubHRun)
    {
        
        
        
        /***************************************对PID参数进行调整*************************************/
        if(Magnetron.usHTime==0)                                      //第一次进入时
        {
          
            //需要对Kd进行置零(解决多段加热)
            Pid.Kd=0;
        }
        //PID系数修正（每magHUPT=30次检查一次，大约半分钟）
        else if((Magnetron.usHTime % magHUPT)==0)     //非第一次后的每magHUPT=30次进入判断一次
        {
               
                //每magHUPT=30次，更新跳跃等级参数Pid.Kd
                if( (uint16_t)(( Magnetron.fCurTemp-Magnetron.fLastTempPrs )*10) < 5 && Pid.Kd <= 25)               //如果每magHUPT=30次温升小于0.5，升级加大功率
                    Pid.Kd++;
                else if( (uint16_t)(( Magnetron.fCurTemp-Magnetron.fLastTempPrs )) > 1 && Pid.Kd >= 1)             //如果每magHUPT=30次温升大于1,降级防止过冲
                    Pid.Kd--;
        }
        
        /***************************************对PID参数进行调整*************************************/
        
        
        
        
        /***************************************升温阶段的温度及压力检查******************************/
        //延迟120次约2分钟，进行采样取值
        if(Magnetron.usHTime==120) 
        {
            //对上次温度进行赋值，只从第120次，约两分钟开始检查
            Magnetron.fLastTempPrs=Magnetron.fCurTemp;
            //对上次压力进行赋值，只从第120次，约两分钟开始检查
            Magnetron.fPreChgLastPressPrs=TPSensor.fPress2;

            //1-升温阶段最后一次压力值清零
            Magnetron.fHeatingLastPressPrs=0.0f;
        }
        //当开始加热两分钟后，进行每magHUT=120次 ，大约,2分钟间隔频率 进行检查
        else if((Magnetron.usHTime>120 && (Magnetron.usHTime % magHUT)==0) )
        {
            //温升检查-且距离目标温度5度之前  进行检查
            if((uint16_t)(Magnetron.usTarTemp -(uint16_t)Magnetron.fCurTemp) > magHUTTT )
            {
                Log_printf(TMPry.ubLogFun,"Temperature increase rate check:Last---%2.2f---Now---%2.2f\r\n",Magnetron.fLastTempPrs,Magnetron.fCurTemp);
                TempUpChk(Magnetron.fLastTempPrs,Magnetron.fCurTemp);  //每120次进入升温情况判定
                
            }
            Magnetron.fLastTempPrs=Magnetron.fCurTemp;         //把本次测量温度赋值并做记录


            
            //压力检查
            Log_printf(TMPry.ubLogFun,"Pressure checking temp-up:Last---%2.2f---Now---%2.2f\r\n",Magnetron.fPreChgLastPressPrs,TPSensor.fPress2);
            PressureChk(Magnetron.fPreChgLastPressPrs,TPSensor.fPress2,TRUE);//升温阶段压力检查
        }
        /***************************************升温阶段的温度及压力检查******************************/
        
        
        
        //2-更新升温阶段最后一次压力值
        Magnetron.fHeatingLastPressPrs=TPSensor.fPress2;
    }
    /*************************升温阶段-结束-（保温阶段排除）****************************************************/
    
    /*************************保温阶段********************************************************************/
    else
    {
//        Log_printf(TMPry.ubLogFun,"Pressure checking 3:Last---%2.2f\r\n",Magnetron.fHeatingLastPressPrs);

        //保温阶段只做压力检查（每magHKT=60次检查一次，大约每1分钟）
        if((Magnetron.usHTime % magHKT)==0) 
        {
            Log_printf(TMPry.ubLogFun,"Pressure checking temp-keep:Last---%2.2f---Now---%2.2f\r\n",Magnetron.fHeatingLastPressPrs,TPSensor.fPress2);
            PressureChk(Magnetron.fHeatingLastPressPrs,TPSensor.fPress2,FALSE); //保温阶段压力检查,比较值是进入保温之前最后一次压力值
        }
        

    
    }
    /*************************保温阶段********************************************************************/

        
    //加热次数加1
    Magnetron.usHTime++;
    //如果大于21600（等价于6个小时），清0
    if(Magnetron.usHTime>=21600)
        Magnetron.usHTime=0;
}

/*
    * @name   HeatingPause
    * @brief  暂停加热
    * @param  
    * @retval None      
*/
static void HeatPause(void)
{
    Magnetron.ucTimeOfSpeedUp=0;              //归零
    Pid.Sv=Magnetron.usTarTemp;               //赋值
    Pid.Pv=Magnetron.fCurTemp;                //赋值
    Pid.Pout=0;
    Pid.Iout=0;
    
    Pid.Rout=0;
    Pid.SEk=0;
    
     //PWM最小值运行
     __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4 ,Pid.Rout);
     //通过电压转换成功率
    UpdatePower(Pid.Rout*5);
    
}

/*
    * @name   HeatingOff
    * @brief  停止加热
    * @param  
    * @retval None      
*/
static void HeatOff(void)
{
//    Log_printf(TMPry.ubLogFun,"Magnetron.HeatOff is runing...\r\n");
    Magnetron.ucTimeOfSpeedUp=0;                        //归零
    Magnetron.usTarTemp=Magnetron.fCurTemp;            //目标值等于当前值
//当前压力与温度 实时被更新，故注释掉以下两行
//    Magnetron.fCurPress=0.0;
//    Magnetron.fCurTemp=0.0;
    Magnetron.fMagPower=0.0;
    Magnetron.usHTime=0;                      //停止加热后，加热次数清零
    Pid.Pout=0;
    Pid.Iout=0;

    Pid.Rout=0;
    Pid.SEk=0;

    //PWM清零
     __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4 ,0);
     //通过电压转换成功率
    UpdatePower(Pid.Rout*5);
    
    

        //判定冷却速率
        if(Magnetron.usCTime==0)                                     //第一次进入时，给上一次测量值赋值
        {
            Magnetron.fLastTempPrs=Magnetron.fCurTemp;
        }
        else if(Magnetron.usCTime >magCDDT && (Magnetron.usCTime % magCDT )==0) //大于magCDDT=120大约2分钟后的每magCDT =60次 约1分钟进行冷却速率的检查
        {
            Log_printf(TMPry.ubLogFun,"TempDownChk is on :%d---Last---%2.2f---Now---%2.2f---\r\n",Magnetron.usCTime,Magnetron.fLastTempPrs,Magnetron.fCurTemp);
            TempDownChk(Magnetron.fLastTempPrs,Magnetron.fCurTemp);  //每60次进入冷却情况判定
            
            Magnetron.fLastTempPrs=Magnetron.fCurTemp;               //把本次测量温度赋值并做记录
        }
        
        //冷却次数加1
        Magnetron.usCTime++;

    //如果大于21600（等价于6个小时），清0
    if(Magnetron.usCTime>=21600)
        Magnetron.usCTime=0;
}
/********************************************************
  End Of File
********************************************************/
