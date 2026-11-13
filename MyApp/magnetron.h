/* Header */
/**
  ******************************************************************************
  * @file           : magnetron.h
  * @brief          : magnetron
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制磁控管
  ******************************************************************************
**/
/* Header */
#ifndef __MAGNETRON_H__
#define __MAGNETRON_H__

#include "myapp.h"

  //宏定义 
#define magVSTD     ((uint16_t)3600)                //定义磁控管 标准 “最大电压”（放大1000倍，3.6v对应1530w）
#define magVC       ((uint8_t)0)                    //Voltage compensation定义磁控管电压补偿0.07V即70mv (20241007针对新电路板v1.420240830补偿值需要修改为零)
#define magVMAX     ((uint16_t)(magVSTD+magVC))     //定义磁控管 实际 “最大电压”
#define magVMIN     ((uint16_t)600)                 //Voltage min磁控管最小电压(为了迅速起震)900
#define magTHL      ((uint16_t)(magVMAX/5))         //Pid.ROut总输出的最大限幅
#define magTLL      ((uint16_t)(magVMIN/5))         //Pid.Rout总输出的最小限幅
#define magSUR      ((uint8_t)20)                   //Speed up relay
#define magHUPT     ((uint8_t)30)                   //Heating Up PID times 升温阶段每多少次进入PID参数的调整(30次约半分钟)
#define magHUT      ((uint8_t)120)                  //Heating Up times 升温阶段每多少次进入检测(120次约2分钟)
#define magHKT      ((uint8_t)60)                   //Heating Keep times 保温阶段每多少次进入检测(60次约1分钟)
#define magCDT      ((uint8_t)60)                   //Cooling down times 冷却阶段每多少次进入温降速率检查(60次1分钟)
#define magCDDT     ((uint8_t)120)                  //Cooling down delay times 冷却阶段后延迟多少次后开始检查(120次2分钟)
#define magHUTTT    ((uint8_t)30)                    //Heating Up temperature to target 距离目标温度多少度后不检测压升

//定义枚举类型


//定义结构体类型
typedef struct
{
    uint8_t  ucHType;                   //0-标准模式；1-爬坡模式；2-功率模式
    uint16_t usHSec;                    //爬坡时间单位秒最大3660秒
    uint8_t ucHPara;                    //加热修正系数
    uint16_t usHTime;                   //加热计算次数
    uint16_t usCTime;                   //Cooling Time 冷却次数
    uint8_t ucMRun;                     //0-停止 1-加热 2-暂停
    ubool_t ubHRun;                     //Holding Run在加热指令运行下是否已经进入保温阶段
    ubool_t ubEnFlag;                   //可持续加热标志,用于多段加热的时候给 加热时间限制 清零的标志
    uint8_t ucTimeOfSpeedUp;            //启动加速阶段运行次数
    uint16_t usTarTemp;                 //目标温度
    float fCurTemp;                     //当前温度
    float fCurPress;                    //当前罐内压力
    float fMagPower;                    //当前磁控管功率
    uint8_t ucMagPower_HH;              //微波功率*100后最高字节数据
    uint8_t ucMagPower_H;               //微波功率*100后次高字节数据
    uint8_t ucMagPower_L;               //微波功率*100后次低字节数据
    uint8_t ucMagPower_LL;              //微波功率*100后最低字节数据
    uint8_t ucTarTemp_H;                //目标温度*100后高字节数据
    uint8_t ucTarTemp_L;                //目标温度*100后低字节数据
    uint32_t ulMagWorkCurTime;          //本次磁控管工作时间
    uint32_t ulMagWorkTotalTime;        //总共磁控管工作时间
    uint8_t ucMagWorkTotalTime_HH;      //磁控管总工工作时间 最高位
    uint8_t ucMagWorkTotalTime_H;       //磁控管总工工作时间 次高位
    uint8_t ucMagWorkTotalTime_L;       //磁控管总工工作时间 次低位
    uint8_t ucMagWorkTotalTime_LL;      //磁控管总工工作时间 最低位
    uint16_t usHeatTimeLimitPara;       //单次加热时间限制（单位min）
    uint16_t usTempMaxLimitPara;        //最大加热温度极限
    ubool_t ubMagWorkCurTimeTreat;      //本次磁控管加热时间指令 需要处理
    ubool_t ubMagWorkTotalTimeTreat;    //总磁控管加热时间指令 需要处理
    ubool_t ubHeatTimeLimitTreat;       //单次加热时间限制设定指令 需要处理
    ubool_t ubTempUpErr;                //unsigned char Temperature Up Err 温升异常
    float   fLastTempPrs;               //float Last Temperature Process 上次测量温度值
    ubool_t ubTempDownErr;              //unsigned char Temperature Down Err  冷却速率异常
    float   fHeatingLastPressPrs;       //float heating last pressure Process 升温阶段最一次检测到的压力值（保温阶段压力检测比较直）
    float   fPreChgLastPressPrs;        //float precharge last pressure Process 预加压完成后延时一段时间的压力值（升温温阶段压力检测比较直）
    ubool_t ubPressUpErr;               //unsigned char Pressure Increasing Err 压升异常
    ubool_t ubHeatOnTreat;              //开始加热指令需要处理
    ubool_t ubHeatOffTreat;             //停止加热指令需要处理
    ubool_t ubHeatPauseTreat;           //暂停加热指令需要处理
    ubool_t ubTempMaxLimitTreat;        //最高加热温度限制设定指令 需要处理
    ubool_t ubTempMaxLimitErrTreat;     //最高温度超限故障  需要处理
    ubool_t ubHeatTempChkFun;           //升温检测功能
    uint8_t ucHeatUpRate;               //升温速率值，实际值*100取整
    ubool_t ubPressChkFun;              //压力检测功能
    uint8_t ucPressChkHeatUpPara;       //升温阶段压力参数，实际值*100取整
    uint8_t ucPressChkHeatKeepPara;     //保温阶段压力参数，实际值*100取整
    ubool_t ubCoolTempChkFun;           //冷却检测功能
    uint8_t ucCoolDownRate;             //冷却速率值，实际值*100取整
    ubool_t ubHeatTempChkFunTreat;      //升温检测功能设置及参数设定 需要处理
    ubool_t ubPressChkFunTreat;         //压力检测功能设置及参数设定 需要处理
    ubool_t ubCoolTempChkFunTreat;      //冷却检测功能设置及参数设定 需要处理
    void (*Init)(void);                 //初始化
    void (*ChangeVol)(uint16_t);        //修改电压
    void (*UpdatePower)(uint16_t);      //更新当前功率
    void (*HeatOn)(void);               //开始加热
    void (*HeatPause)(void);            //暂停加热
    void (*HeatOff)(void);              //停止加热
} Magnetron_t;

typedef struct
{
    uint16_t Sv;                        //目标温度
    float Pv;                           //当前测量温度，存在小数

    float Kp;                           //比例项系数
    float Ki;                           //积分项系数

    float T;                            //采样时间间隔
    float Ti;                           //积分时间系数

    float SEk;                          //累计误差
    float Ka;                           //新增1
    float Kb;                           //新增2
    float Kc;                           //新增3
    uint8_t Kd;                         //跳跃等级

    int Pout;                           //比例项输出
    int Iout;                           //积分项输出
    int Rout;                           //总输出
}Pid_t;
/* extern variables-----------------------------------------------------------*/
extern Magnetron_t  Magnetron;
extern Pid_t Pid;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
