/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-6 11:40:30
 * @LastEditors: ZYT
 * @LastEditTime: 2025-05-26 22:21:33
 * @FilePath: \ITS25_Final_Project\UserCode\Component\Chassis\Chassis.h
 * @Brief: 
 * 
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved. 
 */
#ifndef __CHASSIS_H__
#define __CHASSIS_H__

#define DISTANCE_PER_ROUND 188.5
                                  
#include "Thread_Start.h"
void Chassis_Position_Servo(DJI_t *motor1,DJI_t *motor2, int32_t present_position,int32_t next_position,uint8_t step);
void Chassis_Position_Servo_test(DJI_t *motor1,DJI_t *motor2, int32_t present_position,int32_t next_position,uint8_t step);
void Chassis_Position_Servo_test2(DJI_t *motor1,DJI_t *motor2, int32_t present_position,int32_t next_position,uint8_t step);
void Chassis_Position_Servo_test3(DJI_t *motor1, DJI_t *motor2, int32_t present_position, int32_t next_position, uint8_t step);
void Chassis_Position_Servo_test_4(DJI_t *motor1,DJI_t *motor2, int32_t present_position,int32_t next_position,uint8_t step);
void Chassis_Position_Servo_test_Final(DJI_t *motor1, DJI_t *motor2, int32_t present_position, int32_t next_position, uint8_t step);

#endif // !__CHASSIS_H__
