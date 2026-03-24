/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-2 21:27:30
 * @LastEditors: ChenXuanyu
 * @LastEditTime: 2025-04-2 21:27:30
 * @FilePath: UserCode\Threads\Thread_Start\Thread_Start.h
 * @Brief: 
 * 
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved. 
 */


#ifndef __THREAD_START_H__
#define __THREAD_START_H__

#include "main.h"
#include "cmsis_os.h"
#include "can.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "math.h"
#include "FreeRTOS.h"
#include "task.h"
// #include "io_retargetToUart.h"
#include "SCServo.h"
#include "MI_motor_dev.h"
#include "stdio.h"
#include "string.h"
#include "DJI.h"
#include "wtr_can.h"
#include "Caculate.h"
#include "usart.h"

#include "Action.h"

#include "Tripod.h"
#include "Chassis.h"
#include "Claw.h"
#include "Camera.h"

#include "Thread_Chassis.h"
// #include "Thread_VOFA.h"
#include "Thread_FT.h"
#include "Thread_MI.h"
#include "Thread_DJI.h"


#define PI 3.1416

extern int UART_i;

void Shelf_Init();
void Stack_Init();
void Action_Init();
void Camera_detect(uint8_t Step);

// void StartDefaultTask(void *argument);
#endif // !__THREAD_START_H__
