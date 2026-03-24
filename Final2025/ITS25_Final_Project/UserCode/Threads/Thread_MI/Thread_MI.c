/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-4 23:52:45
 * @LastEditors: ChenXuanyu
 * @LastEditTime: 2025-04-4 23:52:45
 * @FilePath: UserCode\Threads\Thread_MI\Thread_MI.c
 * @Brief: 
 * 
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved. 
 */
#include "Thread_MI.h"
#include "Thread_Start.h"

void Thread_MITask(void *argument)
{
    CANFilterInit(&hcan2);
    MI_motor_init(&MI_Motor,&hcan2);
    MI_motor_enable(&MI_Motor,0x7F);
    MI_motor_setMechPosition2Zero(&MI_Motor);
    MI_motor_controlmode(&MI_Motor, 0, 0 , 0 , 4.5, 4);

    osDelay(1500);
    for(;;){
        Action_Move(&real_shelf[0], &real_shelf[1], &real_stack[0], &real_stack[1], &action[0], MI,1);
        Action_Move(&real_shelf[2], &real_shelf[3], &real_stack[2], &real_stack[3], &action[0], MI,2);
        Action_Move(&real_shelf[4], &real_shelf[5], &real_stack[4], &real_stack[5], &action[0], MI,3);
    }
}




void Thread_MI_Start ()
{
    osThreadId_t Thread_MI_Handle;
    const osThreadAttr_t Thread_MI_attributes = {
        .name       = "Thread_MI",
        .stack_size = 128 * 10,
        .priority   = (osPriority_t)osPriorityAboveNormal,
    };
    Thread_MI_Handle = osThreadNew(Thread_MITask, NULL, &Thread_MI_attributes);
}