/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-6 11:40:30
 * @LastEditors: ChenXuanyu
 * @LastEditTime: 2025-04-6 11:40:50
 * @FilePath: UserCode\Component\Tripod\Tripod.c
 * @Brief:
 *
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved.
 */

#include "Thread_Start.h"

/**
 * @brief  云台角度伺服
 * @param  hmotor 小米电机结构体
 * @param  present_position 此刻云台角度（以初始状态为0度，顺时针旋转）
 * @param  next_position 目标云台角度（以初始状态为0度，顺时针旋转）
 * @param  step 当前步骤序号
 * @retval null
 */
void Tripod_Angle_Servo(MI_Motor_t *hmotor, int8_t present_position, int8_t next_position, uint8_t step)
{
    if (hmotor->MI_Rotate_Step == step) {
        if (present_position < next_position) {
            hmotor->MI_i = hmotor->MI_i + 0.005;
            MI_motor_controlmode(hmotor, 0, hmotor->MI_i, 0, 6.5, 1.9);
            hmotor->MI_Rotate_LastStep = hmotor->MI_Rotate_Step;
            osDelay(2);
            if (hmotor->MI_i >= next_position * 0.5 * PI) {
                // MI_Motor.MI_Rotate_OK = next_position;
                hmotor->MI_Rotate_Step++;
                osDelay(1500);
            }
        } else if (present_position > next_position) {
            hmotor->MI_i = hmotor->MI_i - 0.005;
            MI_motor_controlmode(hmotor, 0, hmotor->MI_i, 0, 6.5, 1.9);
            hmotor->MI_Rotate_LastStep = hmotor->MI_Rotate_Step;
            osDelay(2);
            if (hmotor->MI_i <= next_position * 0.5 * PI) {
                // MI_Motor.MI_Rotate_OK = next_position;
                hmotor->MI_Rotate_Step++;
                osDelay(1500);
            }
        } else if (present_position == next_position) {
            hmotor->MI_Rotate_LastStep = hmotor->MI_Rotate_Step;
            hmotor->MI_Rotate_Step++;
            osDelay(500);
        }
        // if (hmotor->MI_Rotate_OK == present_position )
        // {

        // }
    }
}

/**
 * @brief  云台角度伺服
 * @param  hmotor 小米电机结构体
 * @param  present_position 此刻云台角度（以初始状态为0度，顺时针旋转）
 * @param  next_position 目标云台角度（以初始状态为0度，顺时针旋转）
 * @param  step 当前步骤序号
 * @retval null
 */
void Tripod_Angle_Servo_Final(MI_Motor_t *hmotor, int8_t present_position, int8_t next_position, uint8_t step)
{

    float expect_angle;
    float present_angle;
    float delta_angle;
    float current_angle;

    float omega; // 角速度，rad/s

    float present_time_ms;
    float first_time_ms;

    float present_time_s;
    float first_time_s;
    float current_time_s;

    static TickType_t present_ticks;
    static TickType_t first_ticks;

    present_angle         = present_position * 0.5 * PI;
    expect_angle          = next_position * 0.5 * PI;
    delta_angle           = expect_angle - present_angle;
    hmotor->present_angle = present_angle;
    hmotor->expect_angle  = expect_angle;

    if (hmotor->MI_Rotate_Step == step) {

        if (hmotor->MI_Rotate_LastStep != hmotor->MI_Rotate_Step) // 检测跳变沿
        {
            first_ticks = xTaskGetTickCount();
        }

        present_ticks          = xTaskGetTickCount();
        first_time_ms          = ((float)first_ticks) * portTICK_PERIOD_MS;
        present_time_ms        = ((float)present_ticks) * portTICK_PERIOD_MS;
        first_time_s           = ((float)first_time_ms) / 1000;
        present_time_s         = ((float)present_time_ms) / 1000;
        current_time_s         = present_time_s - first_time_s;
        hmotor->last_time_s    = first_time_s;
        hmotor->present_time_s = present_time_s;
        hmotor->current_time_s = current_time_s;
        if (present_position < next_position) {
            omega         = 2.4;
            current_angle = present_angle + omega * current_time_s;
            if (current_angle >= expect_angle) {
                current_angle = expect_angle;
            }
            hmotor->current_angle = current_angle;
            if (fabs(current_angle - expect_angle) > 0.001) {
                MI_motor_controlmode(hmotor, 0, current_angle, 0, 7.8, 2.9);
                hmotor->MI_Rotate_LastStep = hmotor->MI_Rotate_Step;
                osDelay(1);
            } else {
                hmotor->MI_Rotate_Step++;
                osDelay(700);
            }
        } else if (present_position > next_position) {
            omega         = -2.4;
            current_angle = present_angle + omega * current_time_s;
            if (current_angle <= expect_angle) {
                current_angle = expect_angle;
            }
            hmotor->current_angle = current_angle;
            if (fabs(current_angle - expect_angle) > 0.001) {
                MI_motor_controlmode(hmotor, 0, current_angle, 0, 7.8, 2.9);
                hmotor->MI_Rotate_LastStep = hmotor->MI_Rotate_Step;
                osDelay(1);
            } else {
                hmotor->MI_Rotate_Step++;
                osDelay(700);
            }
        } else if (present_position == next_position) {
            hmotor->MI_Rotate_LastStep = hmotor->MI_Rotate_Step;
            hmotor->MI_Rotate_Step++;
            osDelay(700);
        }
    }
}

/**
 * @brief  云台位置伺服
 * @param  motor 大疆电机结构体(限定为hDJI[0])
 * @param  present_position 此刻云台位置（以正中央为0）
 * @param  next_position 目标云台位置
 * @param  step 当前步骤序号
 * @retval null
 */
void Tripod_Position_Servo(DJI_t *motor, int32_t present_position, int32_t next_position, uint8_t step)
{
    float expect_position;
    float expect_angle;
    expect_position = next_position * UNIT_DISTANCE;
    expect_angle    = (expect_position / PITCH) * GEAR_ANGLE;
    if (motor->DJI_Rotate_Step == step) {
        if (present_position != next_position) {
            positionServo(expect_angle, motor);
            CanTransmit_DJI_1234(&hcan1, motor->speedPID.output, 0, 0, 0);
            motor->DJI_Rotate_LastStep = motor->DJI_Rotate_Step;
            osDelay(2);
            if ((motor->tripod_position >= expect_position - STANDARD_ERROR) && (motor->tripod_position <= expect_position + STANDARD_ERROR)) {
                motor->DJI_Rotate_Step++;
                CanTransmit_DJI_1234(&hcan1, 0, 0, 0, 0);
                osDelay(100);
            }
        } else {
            if (motor->DJI_Rotate_OK == 1) {
                positionServo(expect_angle, motor);
                CanTransmit_DJI_1234(&hcan1, motor->speedPID.output, 0, 0, 0);
                osDelay(2);
            } else if (motor->DJI_Rotate_OK == 0) {
                motor->DJI_Rotate_Step++;
                CanTransmit_DJI_1234(&hcan1, 0, 0, 0, 0);
                osDelay(400);
            }
        }
    }
}

void Tripod_Position_Servo_test(DJI_t *motor, int32_t present_position, int32_t next_position, uint8_t step)
{
    float expect_angle;
    float present_angle;
    float expect_angle_rad;
    float present_angle_rad;
    float expect_position;
    float present_position1;

    float present_time_ms;
    float first_time_ms;

    float present_time_s;
    float first_time_s;
    float current_time_s;
    static TickType_t present_ticks;
    static TickType_t first_ticks;

    present_position1 = present_position * UNIT_DISTANCE;
    expect_position   = next_position * UNIT_DISTANCE;
    expect_angle      = (expect_position / PITCH) * GEAR_ANGLE;
    expect_angle_rad  = expect_angle * 0.01745;
    present_angle     = (present_position1 / PITCH) * GEAR_ANGLE;
    present_angle_rad = present_angle * 0.01745;
    if (motor->DJI_Rotate_Step == step) {

        if (motor->DJI_Rotate_LastStep != motor->DJI_Rotate_Step) // 检测跳变沿
        {
            first_ticks = xTaskGetTickCount();
        }
        present_ticks   = xTaskGetTickCount();
        first_time_ms   = ((float)first_ticks) * portTICK_PERIOD_MS;
        present_time_ms = ((float)present_ticks) * portTICK_PERIOD_MS;
        first_time_s    = ((float)first_time_ms) / 1000;
        present_time_s  = ((float)present_time_ms) / 1000;
        current_time_s  = present_time_s - first_time_s;

        // printf("%f\t%f\t%d\t%d\n",hDJI[0].present_time_s,hDJI[0].last_time_s,hDJI[0].DJI_Rotate_LastStep,hDJI[0].DJI_Rotate_Step);
        // printf("%lu\t%f\t%f\t%f\t%f\n",
        //   first_ticks,
        //        first_time_ms,
        //        present_time_ms,
        //        first_time_s,
        //        present_time_s);

        motor->present_time_s = present_time_s;
        motor->last_time_s    = first_time_s;
        if (present_position != next_position) {
            VelocityPlanning(present_angle_rad, 6.28, 5, expect_angle_rad, current_time_s, &(motor->current_Angle_rad));
            motor->current_Angle = motor->current_Angle_rad / 0.01745;
            positionServo(motor->current_Angle, motor);
            CanTransmit_DJI_1234(&hcan1, motor->speedPID.output, 0, 0, 0);
            motor->DJI_Rotate_LastStep = motor->DJI_Rotate_Step;
            osDelay(3);
            if ((motor->tripod_position >= expect_position - STANDARD_ERROR) && (motor->tripod_position <= expect_position + STANDARD_ERROR)) {
                motor->DJI_Rotate_Step++;
                CanTransmit_DJI_1234(&hcan1, motor->speedPID.output, 0, 0, 0);
                osDelay(400);
            }
        } else {
            if (motor->DJI_Rotate_OK == 1) {
                positionServo(expect_angle, motor);
                CanTransmit_DJI_1234(&hcan1, motor->speedPID.output, 0, 0, 0);
                osDelay(4);
            } else if (motor->DJI_Rotate_OK == 0) {
                motor->DJI_Rotate_Step++;
                CanTransmit_DJI_1234(&hcan1, motor->speedPID.output, 0, 0, 0);
                osDelay(400);
            }
        }
    }
}

/**
 * @brief  云台位置伺服
 * @param  motor 大疆电机结构体(限定为hDJI[0])
 * @param  present_position 此刻云台位置（以正中央为0）
 * @param  next_position 目标云台位置
 * @param  step 当前步骤序号
 * @retval null
 */
void Tripod_Position_Servo_test_Final(DJI_t *motor, int32_t present_position, int32_t next_position, uint8_t step)
{
    float expect_angle;
    expect_angle = ((float)next_position / DISTANCE_PER_ROUND_BRI) * 360;
    if (motor->DJI_Rotate_Step == step) {
        if (present_position != next_position) {
            positionServo_BRI_Final(expect_angle, motor);
            CanTransmit_DJI_1234(&hcan1, motor->speedPID.output, 0, 0, 0);
            motor->DJI_Rotate_LastStep = motor->DJI_Rotate_Step;
            osDelay(1);
            if ((motor->BRI_Data.BRI_Angle >= expect_angle - STANDARD_ERROR) && (motor->BRI_Data.BRI_Angle <= expect_angle + STANDARD_ERROR)) {
                motor->DJI_Rotate_Step++;
                CanTransmit_DJI_1234(&hcan1, 0, 0, 0, 0);
                osDelay(200);
            }
        } else {
            if ((motor->DJI_Rotate_OK == 1) && (motor->DJI_Rotate_Step != 1)) {
                positionServo_BRI_Final(expect_angle, motor);
                CanTransmit_DJI_1234(&hcan1, motor->speedPID.output, 0, 0, 0);
                osDelay(1);
            } else if (motor->DJI_Rotate_OK == 0) {
                motor->DJI_Rotate_Step++;
                CanTransmit_DJI_1234(&hcan1, 0, 0, 0, 0);
                if (motor->DJI_Rotate_Step == motor->Flag + 2) {
                    osDelay(1000);
                }
                osDelay(200);
            }
        }
    }
}