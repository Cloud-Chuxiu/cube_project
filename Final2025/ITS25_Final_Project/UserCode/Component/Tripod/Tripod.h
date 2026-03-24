/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-6 11:40:30
 * @LastEditors: ChenXuanyu
 * @LastEditTime: 2025-04-6 11:40:50
 * @FilePath: UserCode\Component\Tripod\Tripod.h
 * @Brief: 
 * 
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved. 
 */
#ifndef __TRIPOD_H
#define __TRIPOD_H


#include "Thread_Start.h"

#define PITCH 6.28 //齿距
#define GEAR_ANGLE 15.652 //单齿对应角度
#define UNIT_DISTANCE 2 //单位距离2mm
#define STANDARD_ERROR 3.0  // 判断误差：1mm
#define STANDARD_ERROR_CHASSIS 2.5
#define DISTANCE_PER_ROUND_BRI 188.495

typedef enum
{
    N_HALF = -2,
    N_QUARTER = -1, //逆时针旋转90度
    ZERO = 0, //原点
    QUARTER = 1, //顺时针旋转90度
    HALF = -2, //180度
}
tripod_angle_e;//云台角度

typedef enum
{
    STACK_A = -259,
    STACK_B = -345,
    RIGHT_SHELF = -250,
    STACK_C = -115,
    MID_SHELF = 0,
    STACK_D = 115,
    LEFT_SHELF = 250,
    STACK_E = 345,
    STACK_F = 259,
}
tripod_position_e;

void Tripod_Angle_Servo_Final(MI_Motor_t *hmotor, int8_t present_position, int8_t next_position, uint8_t step);
void Tripod_Angle_Servo(MI_Motor_t *hmotor, int8_t present_position, int8_t next_position, uint8_t step);
void Tripod_Position_Servo(DJI_t *motor,int32_t present_position,int32_t next_position,uint8_t step);
void Tripod_Position_Servo_test(DJI_t *motor,int32_t present_position,int32_t next_position,uint8_t step);
void Tripod_Position_Servo_test_Final(DJI_t *motor, int32_t present_position, int32_t next_position, uint8_t step);

// extern float expect_position;
// extern float expect_angle;

#endif // !__TRIPOD_H

