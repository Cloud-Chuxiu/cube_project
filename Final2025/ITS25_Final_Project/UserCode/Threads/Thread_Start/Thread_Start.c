/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-2 19:49:30
 * @LastEditors: ChenXuanyu
 * @LastEditTime: 2025-04-2 19:49:30
 * @FilePath: UserCode\Threads\Thread_Start\Thread_Start.c
 * @Brief:
 *
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved.
 */

#include "Thread_Start.h"

int UART_i = 0;

void StartDefaultTask(void *argument)
{

    Thread_FT_Start();
    Thread_MI_Start();
    Thread_DJI_Start();
    Thread_Chassis_Start();
    Shelf_Init();
    Stack_Init();
    Action_Init();
    HAL_UART_Receive_IT(&huart3, (uint8_t *)detect, 14);

    for (;;) {
        Camera_detect(1);
        printf("%d ,%d ,%d ,%d ,%d ,%d ,%d ,%d ,%d ,%d ,%d ,%d \n",h_FT_STS[BottomClaw].Step,h_FT_STS[BottomClaw].Flag,h_FT_STS[TopClaw].Step,h_FT_STS[TopClaw].Flag,hDJI[4].DJI_Rotate_OK,hDJI[4].DJI_Rotate_Step,hDJI[4].Flag,hDJI[0].DJI_Rotate_OK,hDJI[0].DJI_Rotate_Step,hDJI[0].Flag,MI_Motor.MI_Rotate_Step,MI_Motor.Flag);
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 6; j++) {
                if ((real_stack[i].ID == real_stack[j].ID) && (i != j)) {
                    if ((real_stack[i].set_OK == 1) || (real_stack[j].set_OK == 1)) {
                        real_stack[i].set_OK = 1;
                        real_stack[j].set_OK = 1;
                    }
                }
            }
        }
        
        osDelay(5);
    }
}

void Shelf_Init()
{
    for (int i = 0; i < 6; i++) {
        shelf[i].stack_to_pair.Pairing_OK = 0;
        shelf[i].Pairing_OK               = 0;
        shelf[i].ID                       = i + 1;
        shelf[i].box_ID                   = 0;
        shelf[i].y                        = 1871; // 往前走，直到夹爪后边沿对其铝管后边沿
        if (i < 3) {
            shelf[i].z = 314.5; // 飞特舵机需要向上走的距离  340-251
            shelf[0].x = 520;
            shelf[1].x = 0;
            shelf[2].x = -520;      //525

        } else {
            shelf[i].z = 55; // 飞特舵机需要向上走的距离  551.24(转轴离爪子尖)           1471.85
            shelf[3].x = 520;
            shelf[4].x = 0;
            shelf[5].x = -520;
        }
    }
}

void Stack_Init()
{
    for (int i = 0; i < 6; i++) {
        stack[i].Pairing_OK    = 0;        // 表示没有配对成功
        stack[i].set_OK        = 0;        // 表示没有放任何物体
        stack[i].z_Low         = 107;      // 107是下夹爪应该上升到的距离
        stack[i].z_Low_Folded  = 240;      // 下夹爪叠放
        stack[i].z_High_Folded = 80 + 105; // 上夹爪叠放
        stack[i].z_High        = 80;       // 89是上夹爪应该到的位置
        stack[i].ID            = i + 97;
        stack[i].box_ID        = 0;
        stack['a' - 97].x      = -476;
        stack['a' - 97].y      = -696;
        stack['a' - 97].angle  = QUARTER;

        stack['b' - 97].x     = -689;
        stack['b' - 97].y     = -895;
        stack['b' - 97].angle = HALF;

        stack['c' - 97].x     = -230;
        stack['c' - 97].y     = -895;
        stack['c' - 97].angle = HALF;

        stack['d' - 97].x     = 230;
        stack['d' - 97].y     = -895;
        stack['d' - 97].angle = HALF;

        stack['e' - 97].x     = 689;
        stack['e' - 97].y     = -895;
        stack['e' - 97].angle = HALF;

        stack['f' - 97].x     = 476;
        stack['f' - 97].y     = -696;
        stack['f' - 97].angle = N_QUARTER;
    }
}

void Action_Init()
{
    action[0].Step = 0; /////////////////
    action[1].Step = 1;
    action[2].Step = 0;
    action[3].Step = 0;
    for (int i = 0; i < 4; i++) {
        action[i].ID = i + 1;
    }
}

void Camera_detect(uint8_t Step)
{
    uint8_t index_stack;
    uint8_t index_shelf;
    if ((action[1].Step == Step) && (shelf[0].box_ID >= '1') && (shelf[0].box_ID <= '6')) {
        // 先找出轮空的箱子
        for (int i = 0; i < 6; i++) {
            if ((stack[i].box_ID <= '0') || (stack[i].box_ID >= '7')) {
                index_stack = i;
            }
            for (int j = 0; j < 6; j++) {
                if (stack[i].box_ID == shelf[j].box_ID) {
                    shelf[j].Pairing_OK    = 1;
                    stack[i].Pairing_OK    = 1;
                    shelf[j].stack_to_pair = stack[i];
                }
                // if((stack[i].box_ID))
            }
        }
        for (int i = 0; i < 6; i++) {
            if (shelf[i].Pairing_OK == 0) {
                index_shelf = i;
                if ((i >= 0) && (i <= 2)) {
                    shelf[i].stack_to_pair = shelf[i + 3].stack_to_pair;
                    shelf[i].Pairing_OK    = 1;
                } else {
                    if ((shelf[i - 3].stack_to_pair.ID >= 'a') && (shelf[i - 3].stack_to_pair.ID <= 'b')) {
                        if (index_stack != 'c' - 97) {
                            shelf[i].stack_to_pair = stack['c' - 97];
                            shelf[i].Pairing_OK    = 1;
                        } else {
                            shelf[i].stack_to_pair = stack['d' - 97];
                            shelf[i].Pairing_OK    = 1;
                        }

                    } else if ((shelf[i - 3].stack_to_pair.ID >= 'c') && (shelf[i - 3].stack_to_pair.ID <= 'd')) {
                        if (shelf[i - 3].stack_to_pair.ID == 'c') {
                            if (index_stack != 'd' - 97) {
                                shelf[i].stack_to_pair = stack['d' - 97];
                                shelf[i].Pairing_OK    = 1;
                            } else {
                                shelf[i].stack_to_pair = stack['b' - 97];
                                shelf[i].Pairing_OK    = 1;
                            }

                        } else {
                            if (index_stack != 'c' - 97) {
                                shelf[i].stack_to_pair = stack['c' - 97];
                                shelf[i].Pairing_OK    = 1;
                            } else {
                                shelf[i].stack_to_pair = stack['e' - 97];
                                shelf[i].Pairing_OK    = 1;
                            }
                        }
                    } else if (shelf[i - 3].stack_to_pair.ID >= 'e') {
                        if (index_stack != 'd' - 97) {
                            shelf[i].stack_to_pair = stack['d' - 97];
                            shelf[i].Pairing_OK    = 1;
                        } else {
                            shelf[i].stack_to_pair = stack['c' - 97];
                            shelf[i].Pairing_OK    = 1;
                        }
                    }
                }
            }
        }
        if (index_shelf % 3 == 0) {
            real_shelf[0] = shelf[1];
            real_shelf[1] = shelf[4];
            real_shelf[2] = shelf[2];
            real_shelf[3] = shelf[5];
            real_shelf[4] = shelf[0];
            real_shelf[5] = shelf[3];

            real_stack[0] = shelf[1].stack_to_pair;
            real_stack[1] = shelf[4].stack_to_pair;
            real_stack[2] = shelf[2].stack_to_pair;
            real_stack[3] = shelf[5].stack_to_pair;
            real_stack[4] = shelf[0].stack_to_pair;
            real_stack[5] = shelf[3].stack_to_pair;

        } else if (index_shelf % 3 == 1) {
            real_shelf[0] = shelf[0];
            real_shelf[1] = shelf[3];
            real_shelf[2] = shelf[2];
            real_shelf[3] = shelf[5];
            real_shelf[4] = shelf[1];
            real_shelf[5] = shelf[4];

            real_stack[0] = shelf[0].stack_to_pair;
            real_stack[1] = shelf[3].stack_to_pair;
            real_stack[2] = shelf[2].stack_to_pair;
            real_stack[3] = shelf[5].stack_to_pair;
            real_stack[4] = shelf[1].stack_to_pair;
            real_stack[5] = shelf[4].stack_to_pair;
        } else {
            real_shelf[0] = shelf[0];
            real_shelf[1] = shelf[3];
            real_shelf[2] = shelf[1];
            real_shelf[3] = shelf[4];
            real_shelf[4] = shelf[2];
            real_shelf[5] = shelf[5];

            real_stack[0] = shelf[0].stack_to_pair;
            real_stack[1] = shelf[3].stack_to_pair;
            real_stack[2] = shelf[1].stack_to_pair;
            real_stack[3] = shelf[4].stack_to_pair;
            real_stack[4] = shelf[2].stack_to_pair;
            real_stack[5] = shelf[5].stack_to_pair;
        }
        action[1].Step++;
        action[0].Step = 1;
    }
}
