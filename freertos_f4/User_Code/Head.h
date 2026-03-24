#ifndef __HEAD_H
#define __HEAD_H


#include "stm32f407xx.h"
#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "semphr.h"
void ITS_task1_Start()  ;    //ITS_task1任务开启函数
extern xSemaphoreHandle xMutex_test01;  //定义一个互斥量 （全局）
extern double protected_variable;  //定义一个受保护的变量

#endif /* __HEAD_H */