/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-2 21:27:30
 * @LastEditors: ZYT
 * @LastEditTime: 2025-05-26 23:01:03
 * @FilePath: \ITS25_Final_Project\UserCode\Threads\Thread_CHASSIS\Thread_Chassis.c
 * @Brief:
 *
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved.
 */

#include "Thread_Chassis.h"
#include "Thread_Start.h"

void Thread_ChassisTask(void *argument)
{
    CANFilterInit(&hcan1);

    for (uint8_t i = 0; i < 8; i++) {
        hDJI[i].motorType = M3508;
    }
    DJI_Init();
    osDelay(1500);
    for (;;) {
        Action_Move(&real_shelf[0], &real_shelf[1], &real_stack[0], &real_stack[1], &action[0], CHASSIS, 1);
        Action_Move(&real_shelf[2], &real_shelf[3], &real_stack[2], &real_stack[3], &action[0], CHASSIS, 2);
        Action_Move(&real_shelf[4], &real_shelf[5], &real_stack[4], &real_stack[5], &action[0], CHASSIS, 3);
    }
}

osThreadId_t Thread_Chassis_Handle;

void Thread_Chassis_Start()
{
    const osThreadAttr_t Thread_Chassis_attributes = {
        .name       = "Thread_Chassis",
        .stack_size = 128 * 10,
        .priority   = (osPriority_t)osPriorityAboveNormal,
    };
    Thread_Chassis_Handle = osThreadNew(Thread_ChassisTask, NULL, &Thread_Chassis_attributes);
}