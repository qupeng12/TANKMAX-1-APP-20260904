#ifndef __MYIWDG_H__
#define __MYIWDG_H__

#include "myapp.h"

//定义枚举类型

//定义结构体类型
typedef struct
{
    void (*FeedDog)(void); //喂狗
} MyIWDG_t;

/* extern variables-----------------------------------------------------------*/
extern  MyIWDG_t  MyIWDG;
/* extern function prototypes-------------------------------------------------*/

#endif

