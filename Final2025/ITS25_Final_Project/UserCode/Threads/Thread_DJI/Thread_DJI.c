/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-05 00:18:10
 * @LastEditors: ChenXuanyu
 * @LastEditTime: 2025-04-05 00:18:10
 * @FilePath: UserCode\Threads\Thread_DJI\Thread_DJI.c
 * @Brief:
 *
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved.
 */

#include "Thread_DJI.h"
#include "Thread_Start.h"
// 23*2；6.28

void Thread_DJITask(void *argument)
{
    osDelay(3000);
    for (;;) {
        Action_Move(&real_shelf[0], &real_shelf[1], &real_stack[0], &real_stack[1], &action[0], TRIPOD_DJI,1);
        Action_Move(&real_shelf[2], &real_shelf[3], &real_stack[2], &real_stack[3], &action[0], TRIPOD_DJI,2);
        Action_Move(&real_shelf[4], &real_shelf[5], &real_stack[4], &real_stack[5], &action[0], TRIPOD_DJI,3);
    }
}


void Thread_DJI_Start()
{
    osThreadId_t Thread_DJI_Handle;
    const osThreadAttr_t Thread_DJI_attributes = {
        .name       = "Thread_DJI",
        .stack_size = 128 * 10,
        .priority   = (osPriority_t)osPriorityAboveNormal,
    };
    Thread_DJI_Handle = osThreadNew(Thread_DJITask, NULL, &Thread_DJI_attributes);
}
