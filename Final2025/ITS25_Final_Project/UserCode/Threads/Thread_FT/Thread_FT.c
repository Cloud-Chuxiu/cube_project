/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-4 16:15:45
 * @LastEditors: ChenXuanyu
 * @LastEditTime: 2025-04-4 18:45:20
 * @FilePath: UserCode\Threads\Thread_FT\Thread_FT.c
 * @Brief:
 *
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved.
 */

#include "Thread_FT.h"
#include "Thread_Start.h"

// 1mm是13；

void Thread_FTTask(void *argument)
{
    uint8_t button;
    button = 1;
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    FT_Init();
    Claw_Init();
    FirstAction();
    osDelay(5000);
    while (button == 1) {
        button = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6);

        /* code */
    }
    for (;;) {
        Action_Move(&real_shelf[0], &real_shelf[1], &real_stack[0], &real_stack[1], &action[0], FT_CLAW, 1);
        Action_Move(&real_shelf[2], &real_shelf[3], &real_stack[2], &real_stack[3], &action[0], FT_CLAW, 2);
        Action_Move(&real_shelf[4], &real_shelf[5], &real_stack[4], &real_stack[5], &action[0], FT_CLAW, 3);
    }
}

void Thread_FT_Start()
{
    osThreadId_t Thread_FT_Handle;
    const osThreadAttr_t Thread_FT_attributes = {
        .name       = "Thread_FT",
        .stack_size = 128 * 10,
        .priority   = (osPriority_t)osPriorityAboveNormal,
    };
    Thread_FT_Handle = osThreadNew(Thread_FTTask, NULL, &Thread_FT_attributes);
}
