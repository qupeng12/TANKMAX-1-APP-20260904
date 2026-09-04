/* Header */
/**
  ******************************************************************************
  * @file           : public.h
  * @brief          : public
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           本项目常用英文缩写
  *                 Def         Default
  *                 Det         Detect
  *                 Temp        Temperature
  *                 Press       Pressure
  *                 Mag         Magnetron
  *                 Mcu         Micro Chip Unit
  *                 Hum         Humidty
  *                 Ent         Environment
  *                 CMD         Command
  *                 EC          Error Code
  *                 Err         Error
  *                 Pwd         Password
  *                 Chk         Check
  *                 Pos         Position
  *                 Plat        Platform
  *                 EM          Emergency
  *                 Btn         Button
  *                 Ref         Reference
  *                 SN          Serial Number
  *                 SV          Sensor Valve
  *                 Arr         Array
  *                 Str         String
  *                 Pry         Property
  *                 TM          Tank Max
  *                 Addr        Address
  *                 Para        Parameter
  *                 Fun         Function
  *                 En          Enable
  *                 Vol         Voltage
  *                 Liq         Liquid
  *                 Tar         Target
  *                 Cur         Current
  *                 Con         Compensation
  *                 Sec         Second
  *                 Cnt         Count
  *                 Abs         Absolute
  *                 Rel         Relative
  *                 uc          unsigned char(uint8_t)
  *                 us          unsigned short(uint16_t)
  *                 ul          unsigned long(uint32_t)
  *                 ub          (ubool_t)User-defined

  ******************************************************************************
  */
  /* Header */
#ifndef __PUBLIC_H_
#define __PUBLIC_H_
#include "myapp.h"
/* Public define-------------------------------------------------------------*/
#define LOG_BOOL(name, cond)  Log_printf(TMPry.ubLogFun, "%-20s:%s\r\n", name, (cond) ? "On" : "Off")
#define LOG_OKNG(name, cond)  Log_printf(TMPry.ubLogFun, "%-20s:%s\r\n", name, (cond) ? "OK" : "NG")
//定义下位机软件固件版本号
static const char TMVER[28] = "TANK-MAX-V2.3.8-20250911";
//20250911-v2.3.8更新内容1-初始位置增加泄压阀位置为开的状态条件；2-泄压流程完成增加泄压阀位置为开的状态条件；3-更新AT24存储的默认参数，保持与上位机一致
//20250407上位机发送开始加热指令之前发送一次上位机状态指令，之后，每三秒种发送上位机状态指令
//20250327上位机发送开始加热指令之前发送一次上位机状态指令，之后，每一秒种发送上位机状态指令
//20250316升温速率由每一分钟检测频率修改为每两分钟
static const char TMSN[18] = "PS1217B292xxxx";      //26沈阳化工研究院PS1217B29270002苏州海关xxx28苏州质检院 PS1217B29300001武汉海关
#define pubHUART_DEBUG      (USART1)              //串口输出printf (ch340)
//以下定义AT24-EEPROM各功能参数的地址
#define pubAT24MAX_ADDR     ((uint16_t)65535)     //AT24 EEPROM 的最大地址
//第一页
#define pubREF_ADDR         ((uint8_t)0)          //各功能参数首地址
#define pubSN_ADDR          (pubREF_ADDR)         //仪器序列号地址，长度18字节
//第二页
#define pubPRESSZERO_ADDR               (pubREF_ADDR+(uint8_t)128)                    //Pressure Zero 压力校准用的相对压力零点 ,存储长度4字节(第一个字节符号0为正 1为负，第二字节整数部分，第三字节存小数部分,第四字节预留)
#define pubPRECHARGETIMEOUT_ADDR        (pubPRESSZERO_ADDR+(uint8_t)4)                //PreCharge TimeOut 预加压超时参数，存储长度4字节(第一、二个字节存时间设定，第三、四字节预留)
#define pubDISCHARGETIMEOUT_ADDR        (pubPRECHARGETIMEOUT_ADDR+(uint8_t)4)         //DisCharge TimeOut 泄压超时参数，存储长度4字节(第一、二个字节存时间设定，第三、四字节预留)
#define pubTEMPMAXLIMIT_ADDR            (pubDISCHARGETIMEOUT_ADDR+(uint8_t)4)         //Temperature Max Limit  仪器最高温度限制，存储长度4字节
#define pubPRESSMAXLIMIT_ADDR           (pubTEMPMAXLIMIT_ADDR+(uint8_t)4)             //Pressure Max Limit 仪器最高压力限制，存储长度4字节
#define pubDEFAULTTEMPOFRESET_ADDR      (pubPRESSMAXLIMIT_ADDR+(uint8_t)4)            //Default Temperature of Reset 复位默认温度设定，存储长度4字节
#define pubTEMPZERO_ADDR                (pubDEFAULTTEMPOFRESET_ADDR+(uint8_t)4)       //Temperature Zero 温度校准用的相对温度零点，存储长度4字节
#define pubTOTALTIMEOFMAG_ADDR          (pubTEMPZERO_ADDR+(uint8_t)4)                 //Total Time Of Magnetron 磁控管总使用时间，存储长度4字节，单位秒
#define pubHEATTIMELIMIT_ADDR           (pubTOTALTIMEOFMAG_ADDR+(uint8_t)4)           //Heating Time Limit 单次加热时间限制，存储长度4字节，单位分
#define pubDISCHARGEPRSDELAY_ADDR       (pubHEATTIMELIMIT_ADDR+(uint8_t)4)            //Drain Process Delay 泄压流程延时时间，存储长度4字节，单位秒
#define pubCOOLINGHL_ADDR               (pubDISCHARGEPRSDELAY_ADDR+(uint8_t)4)        //Cooling High Lever 冷却流量上限设定，存储长度4字节，单位L/Min
#define pubCOOLINGLL_ADDR               (pubCOOLINGHL_ADDR+(uint8_t)4)                //Cooling Low Lever 冷却流量下限设定，存储长度4字节，单位L/Min
#define pubPRECHARGEPRSTIMECLEAR_ADDR   (pubCOOLINGLL_ADDR+(uint8_t)4)                //PreCharge Process Time Clear 预加压流程清洗时间参数设定，存储长度4字节，单位秒
#define pubHEATUPCHKFUN_ADDR            (pubPRECHARGEPRSTIMECLEAR_ADDR+(uint8_t)4)    //Heating Up Check Function 升温检测功能设置，存储长度4字节
#define pubHEATUPCHKPARA_ADDR           (pubHEATUPCHKFUN_ADDR+(uint8_t)4)             //Heating Up Check Parameter 升温检测参数设定，存储长度4字节，单位C/Min
#define pubPRESSCHKFUN_ADDR             (pubHEATUPCHKPARA_ADDR+(uint8_t)4)            //Pressure Check Function 压力检测功能设置，存储长度4字节
#define pubPRESSCHKHEATUPPARA_ADDR      (pubPRESSCHKFUN_ADDR+(uint8_t)4)              //Pressure Check Heating Up Parameter 压力检测升温阶段参数设置，存储长度4字节，单位MPa
#define pubPRESSCHKHEATKEEPPARA_ADDR    (pubPRESSCHKHEATUPPARA_ADDR+(uint8_t)4)       //Pressure Check Heating Keep Parameter 压力检测保温阶段参数设置，存储长度4字节，单位MPa
#define pubCOOLDOWNCHKFUN_ADDR          (pubPRESSCHKHEATKEEPPARA_ADDR+(uint8_t)4)     //Cooling Down Check Function         冷却检测功能设置，储长度4字节
#define pubCOOLDOWNCHKPARA_ADDR         (pubCOOLDOWNCHKFUN_ADDR+(uint8_t)4)           //Cooling Down Check Parameter        冷却检测参数设定，存储长度4字节，单位C/Min
#define pubPRESSSENSORZEROPARA_ADDR     (pubCOOLDOWNCHKPARA_ADDR+(uint8_t)4)          //Pressure Sensor Zero Parameter      压力传感器零点参数设定，存储长度4字节，单位MPa
#define pubLOGFUN_ADDR                  (pubPRESSSENSORZEROPARA_ADDR+(uint8_t)4)      //Log function                        打印日志功能设置，存储长度4字节
//第三页
#define pubTOTALNUMOFFAULT_ADDR         (pubREF_ADDR+(uint16_t)256)                   //Total Number Of Fault 总故障数量 ，长度4字节
#define pubFIRSTFAULT_ADDR              (pubTOTALNUMOFFAULT_ADDR+(uint8_t)4)          //First Fault 第1条故障信息存取的起始地址，长度6字节(日期4字节+报警码1字节+报警等级1字节)
#define pubMAXLIMITFLAG_ADDR            (pubAT24MAX_ADDR-pubREF_ADDR)                 //Max Limit Flag 最大限制标志（用于记录是否已经被初始化存0x55）

//以下定义仪器属性的默认初始值
#define pubPRESSZERO_DEFVALUE               ((uint32_t)0x01000100)                  //Pressure Zero Default Value压力校准用的相对压力零点 ,存储长度4字节,初始值-0.01f
#define pubPRECHARGETIMEOUT_DEFVALUE        ((uint16_t)120)                         //PreCharge TimeOut Default Value预加压超时参数，存储长度4字节,初始值180
#define pubDISCHARGETIMEOUT_DEFVALUE        ((uint16_t)480)                         //DisCharge TimeOut Default Value泄压超时参数，存储长度4字节，初始值480
#define pubTEMPMAXLIMIT_DEFVALUE            ((uint16_t)285)                         //Temperature Max Limit  Default Value仪器最高温度限制，存储长度4字节，初始值300
#define pubPRESSMAXLIMIT_DEFVALUE           ((uint16_t)20)                          //Pressure Max Limit Default Value仪器最高压力限制，存储长度4字节，初始值20
#define pubDEFAULTTEMPOFRESET_DEFVALUE      ((uint16_t)60)                          //Default Temperature of Reset Default Value复位默认温度设定，存储长度4字节，初始值60
#define pubTEMPZERO_DEFVALUE                ((uint16_t)0)                           //Temperature Zero Default Value温度校准用的相对温度零点，存储长度4字节，初始值0
#define pubTOTALTIMEOFMAG_DEFVALUE          ((uint16_t)0)                           //Total Time Of Magnetron Default Value磁控管总使用时间，存储长度4字节，单位秒，初始值0
#define pubHEATTIMELIMIT_DEFVALUE           ((uint16_t)180)                         //Heating Time Limit Default Value单次加热时间限制，存储长度4字节，单位分，初始值180
#define pubDISCHARGEPRSDELAY_DEFVALUE       ((uint16_t)46)                          //Drain Process Delay Default Value泄压流程延时时间，存储长度4字节，单位秒，初始值40
#define pubCOOLINGHL_DEFVALUE               ((uint8_t)9)                            //Cooling High Lever Defaullt Value 冷却流量上限，储长度4字节，单位除以10L/Min，初始值9（0.9L/Min）
#define pubCOOLINGLL_DEFVALUE               ((uint8_t)3)                            //Cooling Low Lever Defaullt Value 冷却流量下限，储长度4字节，单位除以10L/Min，初始值3（0.3L/Min）
#define pubPRECHARGEPRSTIMECLEAR_DEFVALUE   ((uint8_t)2)                            //PreCharge Process Time Clear Default Value 预加压流程清洗时间参数设定，存储长度4字节，单位秒，初始值2s
#define pubHEATUPCHKFUN_DEFVALUE            ((uint8_t)1)                            //Heating Up Check Function 升温检测功能设置，存储长度4字节，初始1默认打开
#define pubHEATUPCHKPARA_DEFVALUE           ((uint8_t)10)                           //Heating Up Check Parameter 升温检测参数设定，存储长度4字节，单位C/Min，初始值为10（实际0.1C/Min）
#define pubPRESSCHKFUN_DEFVALUE             ((uint8_t)1)                            //Pressure Check Function 压力检测功能设置，存储长度4字节，初始1默认打开
#define pubPRESSCHKHEATUPPARA_DEFVALUE      ((uint8_t)10)                           //Pressure Check Heating Up Parameter 压力检测升温阶段参数设置，存储长度4字节，单位MPa,初始值为10（实际0.1MPa）
#define pubPRESSCHKHEATKEEPPARA_DEFVALUE    ((uint8_t)50)                           //Pressure Check Heating Keep Parameter 压力检测保温阶段参数设置，存储长度4字节，单位MPa,初始值为50（实际0.5MPa）
#define pubCOOLDOWNCHKFUN_DEFVALUE          ((uint8_t)1)                            //Cooling Down Check Function         冷却检测功能设置，储长度4字节，初始1默认打开
#define pubCOOLDOWNCHKPARA_DEFVALUE         ((uint8_t)10)                           //Cooling Down Check Parameter        冷却检测参数设定，存储长度4字节，单位C/Min，初始值为10（实际0.1C/Min）
#define pubPRESSSENSORZEROPARA_DEFVALUE     ((uint8_t)5)                            //Pressure Sensor Zero Parameter      压力传感器零点参数设定，存储长度4字节，单位MPa,初始值为5（实际0.05MPa）
#define pubLOGFUN_DEFVALUE                  ((uint8_t)1)                            //Log function                        打印日志功能设置，存储长度4字节

//用于测试代码时间
#define pubNS_PER_SYS_TICK                  (13.8889f)                              //1000/72MHZ~=13.889us
//上位机状态缓冲池宏定义
#define pubALIVENUM                         ((uint8_t)15)                            //Alive Num 上位机状态缓冲池数值
//封装printf函数
#define Log_printf(sw, format,...)\
        do{\
            if(sw){\
                    printf("[ %s-> ] "format,__func__, ##__VA_ARGS__);\
                  }\
          }while(0)

//定义枚举类型 -> TRUE/FALSE位
typedef enum
{
    FALSE = 0U,
    TRUE = !FALSE
} ubool_t;

typedef enum
{
    FAILED = 0U,
    PASSED = !FAILED
} TestStatus_t;

//定义枚举类型-> BIT位
typedef enum
{
    BIT0 = (uint8_t)(0x01 << 0),
    BIT1 = (uint8_t)(0x01 << 1),
    BIT2 = (uint8_t)(0x01 << 2),
    BIT3 = (uint8_t)(0x01 << 3),
    BIT4 = (uint8_t)(0x01 << 4),
    BIT5 = (uint8_t)(0x01 << 5),
    BIT6 = (uint8_t)(0x01 << 6),
    BIT7 = (uint8_t)(0x01 << 7),


}BIT_t;
//定义枚举类型-> 模拟I2C协议的应答信号
typedef enum
{
    ACK = GPIO_PIN_RESET,
    NACK = GPIO_PIN_SET,

}ACK_enum_t;


//定义仪器属性结构体
typedef struct
{
    ubool_t ubPost;                     //0-关闭主动上报；1-打开主动上报
    ubool_t ubCrossChkFun;              //unsign char Cross Check Function 是否打开交叉检测功能 0-关闭；1-打开
    ubool_t ubUpdating;                 //正在刷新0-不在运行；1-正在运行
    uint16_t usYears;                   //仪器属性当前年份
    uint8_t  ucMouths;                  //仪器属性当前月份
    uint8_t  ucDays;                    //仪器属性当前日期
    uint8_t  ucTempOfAirDelta;          //仪器气体温度与载荷液温度差
    float fDefTempOfResetPara;          //仪器属性默认复位开罐温度设定(初始值76.0f)
    float fDefTempOfResetOffset;        //仪器属性默认复位开罐温度偏移量（用于打开安全锁前提条件）（初始值1.0f）
    uint32_t ulTotalNumOfFaultPara;     //仪器黑匣子记录严重故障条数
    ubool_t ubOriginPosPry;             //仪器属性是否在初始位置Origin position property
    ubool_t ubEnergyPlatPry;            //仪器属性能源平台是否正常Energy platform property
    ubool_t ubOriginPosTreat;           //初始位置查询指令是否已处理，0-不需要处理，1-需要处理
    ubool_t ubEnergyPlatTreat;          //能源平台查询指令是否已处理，0-不需要处理，1-需要处理
    ubool_t ubSVTreat;                  //传感器及电磁阀查询指令是否已处理，0-不需要处理，1-需要处理
    ubool_t ubSNTreat;                  //序列号查询指令是否已处理，0-不需要处理，1-需要处理
    ubool_t ubVerTreat;                 //固件版本号查询指令是否已处理，0-不需要处理，1-需要处理
    ubool_t ubDefTempOfResetTreat;      //仪器属性默认复位开罐温度设定指令 需要处理
    ubool_t ubHandShakeTreat;           //仪器握手指令是否已处理，0-不需要处理，1-需要处理
    ubool_t ubDateSetTreat;             //仪器设定日期指令是否已经处理，0-不需要处理，1-需要处理
    ubool_t ubPrintEEPRomTreat;         //仪器黑匣子打印指令是否已经处理，0-不需要处理，1-需要处理
    ubool_t ubClosePosChkTreat;         //查询初始位置指令是否已经处理，0-不需要处理，1-需要处理
    ubool_t ubEmBtnChkTreat;            //查询急停开罐指令是否已经处理，0-不需要处理，1-需要处理
    ubool_t ubCrossChkOnTreat;          //打开位置互锁指令是否已经处理，0-不需要处理，1-需要处理
    ubool_t ubCrossChkOffTreat;         //关闭位置互锁指令是否已经被处理，0-不需要处理，1-需要处理
    ubool_t ubLogFun;                   //打印日志功能是否启用，0-不启用，1-启用
    ubool_t ubLogFunTreat;              //打印日志功能设置需要处理
    ubool_t ubAliveHeat;                //上位机状态加热标志
    uint8_t ucAliveCnt;                 //上位机状态计数器
    void(*Update)(void);                //刷新所有气缸位置传感器状态
    ubool_t(*EnergyPlatChk)(void);      //Energy plateform check 能源平台检测
    ubool_t(*OriginPosChk)(void);       //Original position check 初始位置检测
    ubool_t(*EnHeating)(void);          //检测是否可以加热
    ubool_t(*ClosePosChk)(void);        //Close position check 闭合位置检测
    ubool_t(*ChgPosChk)(void);          //Charge Position Check 加压位置检测
    void (*vGetStartTime)(uint32_t*, uint32_t*);                         //获取起始时间
    void (*vGetIntervalTime)(uint32_t, uint32_t, uint32_t*, uint32_t*);    //获取时间间隔 

}TMPry_t;

extern TMPry_t TMPry;



/* extern variables-----------------------------------------------------------*/


#endif
/********************************************************
  End Of File
********************************************************/
