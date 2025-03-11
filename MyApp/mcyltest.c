/* Header */
/**
  ******************************************************************************
  * @file           : mcyltest.c
  * @brief          : mcyltest
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.10
  * @note           :Motion Cylinder Test
  *                 
  *                 
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static void Init(void);                          //初始化
static void Save(void);                          //存储数据
static void Reset(void);                         //重置所有数据
static void Run(void);                        //打开低压气源总阀

/* Public variables-----------------------------------------------------------*/

MCylTest_t  MCylTest = 
{
    FALSE,
    FALSE,
    0,
    0,
    Init,
    Save,
    Reset,
    Run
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
    //从AT24芯片中读取之前的总运行次数
    MCylTest.TT=AT24.Read_Multi_Bytes(0,4); //从AT24芯片的地址0x00位置，读取4个字节的数据
    //本次运行数量清零
    MCylTest.T=1;
}
/*
    * @name   Save
    * @brief  存储数据
    * @param  None                                  
    * @retval None      
*/
static void Save(void)
{
    //从AT24芯片的地址0x00位置，读取4个字节的数据
    MCylTest.TT=AT24.Read_Multi_Bytes(0,4);
    //更新AT24芯片中总运行次数
    AT24.Write_Multi_Bytes(0x00,(uint32_t)(MCylTest.TT+MCylTest.T),4);//覆盖AT24芯片地址0x00位置的4个字节数据
    //再次更新
    MCylTest.TT=AT24.Read_Multi_Bytes(0,4);
    
}

/*
    * @name   Reset
    * @brief  重置所有数据
    * @param  None                                  
    * @retval None      
*/
static void Reset(void)
{
    MCylTest.T=1;                                       //当前运行次数
    MCylTest.TT=0;                                      //总运行次数
    //更新AT24芯片中总运行次数
    AT24.Write_Multi_Bytes(0x00,0,4);//覆盖AT24芯片地址0x00位置的4个字节数据 ,清零
    
}
/*
    * @name   Run
    * @brief  运动
    * @param  None 
    * @retval None      
*/
static void Run(void)
{
    if(MCylTest.Swh)//如果开关打开
    {
        //打印统计数据
        printf("总运行数：%d \r\n",MCylTest.TT);
        printf("当前运行数：%d \r\n",MCylTest.T);
         MCylTest.Sta=TRUE;
        if(!EmStop.ubErr&&!AirPress.ubErr)//
        {
            if(TMPry.OriginPosChk()) //初始位置检测
            {
                HAL_Delay(500);
                //1、归中罐盖 成功
                if(CylRotate.Regress()) 
                {
                    HAL_Delay(500);
                    //2、下降罐盖 成功
                    if(CylLift.Down())
                    {
                        //3、夹紧罐盖 成功
                        if(CylClamp.Clamp())
                        {
                            HAL_Delay(500);
                            //4、上锁 成功
                            if(CylLock.Lock())
                            {
                                HAL_Delay(500);
                                //5、打开泄压阀 成功
                                if(CylDrain.DisCharge())
                                {
                                    HAL_Delay(500);
                                    //6、关闭舱门 成功
                                    if(CylDoor.Close())
                                    {

                                        printf("当前第%d次-操作完毕-正向！\r\n",MCylTest.T);
                                        MCylTest.T++;
                                        //满20次自动记录数据，并重新开始记录当前次数
                                        if(MCylTest.T>20)
                                        {
                                            //减小1
                                            MCylTest.T=MCylTest.T-1;
                                            //保存一次数据
                                            MCylTest.Save();
                                            //对当前计数进行置1
                                            MCylTest.T=1;
                                            
                                        
                                        }
                                        HAL_Delay(500);
                                    
                                    }
                                    else
                                        printf("A6.关闭舱门失败！\r\n");
                                
                                
                               }
                                else
                                    printf("A5.打开泄压阀失败！\r\n");
                            
                            }
                            else
                                printf("A4.上锁失败！\r\n");
                        
                        }
                        else
                            printf("A3.夹紧卡箍失败！\r\n");
                    
                    }
                    else
                        printf("A2.下降罐盖失败！\r\n");
                
                }
                else
                    printf("A1.归中罐盖失败！\r\n");
            
            }
            else                //走复位流程
            {
                //1、打开舱门 成功
                if(CylDoor.Open())
                {
                    HAL_Delay(500);
                    //2、关闭泄压阀 成功
                    if(CylDrain.PreServe())
                    {
                        HAL_Delay(500);
                        //3、解锁 成功
                        if(CylLock.Unlock())
                        {
                            HAL_Delay(500);
                            //4.松开罐盖 成功
                            if(CylClamp.Release())
                            {
                                HAL_Delay(500);
                                //5.提升罐盖 成功
                                
                                if(CylLift.Up())
                                {
                                    HAL_Delay(500);
                                    //6.转开罐盖 成功
                                    if(CylRotate.Diversion())
                                    {
                                        printf("当前第%d次-操作完毕-逆向！\r\n",MCylTest.T);
                                        MCylTest.T++;
                                        //满20次自动记录数据，并重新开始记录当前次数
                                        if(MCylTest.T>20)
                                        {
                                            //减小1
                                            MCylTest.T=MCylTest.T-1;
                                            //保存一次数据
                                            MCylTest.Save();
                                            //对当前计数进行置1
                                            MCylTest.T=1;
                                            
                                        
                                        }
                                        HAL_Delay(500);
                                    }
                                    else
                                        printf("B6.转开罐盖失败！\r\n");
                                
                                }
                                else
                                    printf("B5.提升罐盖失败！\r\n");
                            
                            }
                            else
                                printf("B4.松开罐盖失败！\r\n");
                        
                        }
                        else
                            printf("B3.解锁 失败！\r\n");
                    
                    }
                    else
                        printf("B2.关闭泄压阀失败！\r\n");
                }
                else
                    printf("B1.打开舱门失败！\r\n");
            }
        
        }
         else
         {
            printf("C.不具备运动机构疲劳测试条件\r\n");
         }

     MCylTest.Sta=FALSE;
    }

}


/********************************************************
  End Of File
********************************************************/
