/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-6 11:40:30
 * @LastEditors: ZYT
 * @LastEditTime: 2025-05-26 23:11:06
 * @FilePath: \ITS25_Final_Project\UserCode\Component\Chassis\Chassis.c
 * @Brief:
 *
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved.
 */

#include "Thread_Start.h"

/**
 * @brief  底盘位置伺服
 * @param  motor 大疆电机结构体
 * @param  present_position 此刻云台位置（以正中央为0）
 * @param  next_position 目标云台位置
 * @param  step 当前步骤序号
 * @retval null
 */
void Chassis_Position_Servo(DJI_t *motor1, DJI_t *motor2, int32_t present_position, int32_t next_position, uint8_t step)
{
    float expect_angle;
    expect_angle = ((float)next_position / DISTANCE_PER_ROUND) * 360;
    if (motor1->DJI_Rotate_Step == step) {
        if (present_position != next_position) {
            positionServo_encoder(expect_angle, motor1);
            CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, -(motor1->speedPID.output), 0, 0);
            motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
            osDelay(4);
            if ((motor1->encoderData.encoder_Angle >= expect_angle - STANDARD_ERROR) && (motor1->encoderData.encoder_Angle <= expect_angle + STANDARD_ERROR)) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(400);
            }
        } else {
            if (motor1->DJI_Rotate_OK == 1) {
                positionServo_encoder(expect_angle, motor1);
                CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, -(motor1->speedPID.output), 0, 0);
                motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
                osDelay(4);
            } else if (motor1->DJI_Rotate_OK == 0) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(400);
            }
        }
    }
}

void Chassis_Position_Servo_test(DJI_t *motor1, DJI_t *motor2, int32_t present_position, int32_t next_position, uint8_t step)
{
    float expect_angle;
    float present_angle;
    uint32_t time_ms;
    float time_s;
    //  TickType_t ticks = xTaskGetTickCount();
    expect_angle  = ((float)next_position / DISTANCE_PER_ROUND) * 360;
    present_angle = ((float)present_position / DISTANCE_PER_ROUND) * 360;

    if (motor1->DJI_Rotate_Step == step) {
        if (present_position != next_position) {

            // time_ms = ticks * portTICK_PERIOD_MS;
            // time_s = time_ms/1000;
            positionServo(expect_angle, motor1);
            positionServo(-expect_angle, motor2);
            CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, motor2->speedPID.output, 0, 0);

            motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
            osDelay(3);
            if ((motor1->AxisData.AxisAngle_inDegree >= expect_angle - STANDARD_ERROR) && (motor1->AxisData.AxisAngle_inDegree <= expect_angle + STANDARD_ERROR) && (motor2->AxisData.AxisAngle_inDegree <= -expect_angle + STANDARD_ERROR) && (motor2->AxisData.AxisAngle_inDegree >= -expect_angle - STANDARD_ERROR)) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(400);
            }
        } else {
            if (motor1->DJI_Rotate_OK == 1) {
                positionServo(expect_angle, motor1);
                positionServo(-expect_angle, motor2);
                CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, motor2->speedPID.output, 0, 0);
                motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
                osDelay(3);
            } else if (motor1->DJI_Rotate_OK == 0) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(400);
            }
        }
    }
}

void Chassis_Position_Servo_test2(DJI_t *motor1, DJI_t *motor2, int32_t present_position, int32_t next_position, uint8_t step)
{
    float expect_angle;
    float present_angle;
    float expect_angle_rad;
    float present_angle_rad;

    float present_time_ms;
    float first_time_ms;

    float present_time_s;
    float first_time_s;
    float current_time_s;
    static TickType_t present_ticks;
    static TickType_t first_ticks;

    expect_angle     = ((float)next_position / DISTANCE_PER_ROUND) * 360;
    expect_angle_rad = expect_angle * 0.01745;

    present_angle     = ((float)present_position / DISTANCE_PER_ROUND) * 360;
    present_angle_rad = expect_angle * 0.01745;
    if (motor1->DJI_Rotate_Step == step) {
        if (motor1->DJI_Rotate_LastStep != motor1->DJI_Rotate_Step) // 检测跳变沿
        {
            first_ticks = xTaskGetTickCount();
        }
        present_ticks   = xTaskGetTickCount();
        first_time_ms   = first_ticks * portTICK_PERIOD_MS;
        present_time_ms = present_ticks * portTICK_PERIOD_MS;
        first_time_s    = ((float)first_time_ms) / 1000;
        present_time_s  = ((float)present_time_ms) / 1000;
        current_time_s  = present_time_s - first_time_s;

        motor1->present_time_s = present_time_s;
        motor1->last_time_s    = first_time_s;
        motor2->present_time_s = present_time_s;
        motor2->last_time_s    = first_time_s;

        if (present_position != next_position) {

            VelocityPlanning(present_angle_rad, 6.0, 2.0, expect_angle_rad, current_time_s, &(motor1->current_Angle_rad));
            VelocityPlanning(present_angle_rad, 6.0, 2.0, expect_angle_rad, current_time_s, &(motor2->current_Angle_rad));
            motor1->current_Angle = motor1->current_Angle_rad / 0.01745;
            motor2->current_Angle = motor2->current_Angle_rad / 0.01745;
            positionServo_encoder(motor1->current_Angle, motor1);
            positionServo_encoder(motor2->current_Angle, motor2);
            CanTransmit_DJI_5678(&hcan1, -motor1->speedPID.output, motor2->speedPID.output, 0, 0);
            motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
            osDelay(3);
            if ((motor1->AxisData.AxisAngle_inDegree >= expect_angle - STANDARD_ERROR) && (motor1->AxisData.AxisAngle_inDegree <= expect_angle + STANDARD_ERROR) && (motor2->AxisData.AxisAngle_inDegree <= -expect_angle + STANDARD_ERROR) && (motor2->AxisData.AxisAngle_inDegree >= -expect_angle - STANDARD_ERROR)) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(400);
            }
        } else {
            if (motor1->DJI_Rotate_OK == 1) {
                positionServo_encoder(expect_angle, motor1);
                positionServo_encoder(expect_angle, motor2);
                CanTransmit_DJI_5678(&hcan1, -motor1->speedPID.output, motor2->speedPID.output, 0, 0);
                motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
                osDelay(3);
            } else if (motor1->DJI_Rotate_OK == 0) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(400);
            }
        }
    }
}

void Chassis_Position_Servo_test3(DJI_t *motor1, DJI_t *motor2, int32_t present_position, int32_t next_position, uint8_t step)
{
    float expect_angle;
    float present_angle;
    float expect_angle_rad;
    float present_angle_rad;

    float present_time_ms;
    float first_time_ms;

    float present_time_s;
    float first_time_s;
    float current_time_s;
    static TickType_t present_ticks;
    static TickType_t first_ticks;

    expect_angle     = ((float)next_position / DISTANCE_PER_ROUND) * 360;
    expect_angle_rad = expect_angle * 0.01745;

    present_angle     = ((float)present_position / DISTANCE_PER_ROUND) * 360;
    present_angle_rad = expect_angle * 0.01745;
    if (motor1->DJI_Rotate_Step == step) {
        if (motor1->DJI_Rotate_LastStep != motor1->DJI_Rotate_Step) // 检测跳变沿
        {
            first_ticks = xTaskGetTickCount();
        }
        present_ticks   = xTaskGetTickCount();
        first_time_ms   = (float)first_ticks * portTICK_PERIOD_MS;
        present_time_ms = (float)present_ticks * portTICK_PERIOD_MS;
        first_time_s    = ((float)first_time_ms) / 1000;
        present_time_s  = ((float)present_time_ms) / 1000;
        current_time_s  = present_time_s - first_time_s;

        motor1->present_time_s = present_time_s;
        motor1->last_time_s    = first_time_s;
        motor2->present_time_s = present_time_s;
        motor2->last_time_s    = first_time_s;

        if (present_position != next_position) {

            VelocityPlanning(present_angle_rad, 2.0, 2.0, expect_angle_rad, current_time_s, &(motor1->current_Angle_rad));
            VelocityPlanning(-present_angle_rad, 2.0, 2.0, -expect_angle_rad, current_time_s, &(motor2->current_Angle_rad));
            motor1->current_Angle = motor1->current_Angle_rad / 0.01745;
            motor2->current_Angle = motor2->current_Angle_rad / 0.01745;
            positionServo(motor1->current_Angle, motor1);
            positionServo(motor2->current_Angle, motor2);
            CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, motor2->speedPID.output, 0, 0);
            motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
            osDelay(3);
            if ((motor1->AxisData.AxisAngle_inDegree >= expect_angle - STANDARD_ERROR) && (motor1->AxisData.AxisAngle_inDegree <= expect_angle + STANDARD_ERROR) && (motor2->AxisData.AxisAngle_inDegree <= -expect_angle + STANDARD_ERROR) && (motor2->AxisData.AxisAngle_inDegree >= -expect_angle - STANDARD_ERROR)) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(400);
            }
        } else {
            if (motor1->DJI_Rotate_OK == 1) {
                positionServo(expect_angle, motor1);
                positionServo(-expect_angle, motor2);
                CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, motor2->speedPID.output, 0, 0);
                motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
                osDelay(3);
            } else if (motor1->DJI_Rotate_OK == 0) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(400);
            }
        }
    }
}

void Chassis_Position_Servo_test_4(DJI_t *motor1, DJI_t *motor2, int32_t present_position, int32_t next_position, uint8_t step)
{
    float expect_angle;
    float present_angle;
    expect_angle  = ((float)next_position / DISTANCE_PER_ROUND) * 360;
    present_angle = ((float)present_position / DISTANCE_PER_ROUND) * 360;

    if (motor1->DJI_Rotate_Step == step) {
        if (present_position != next_position) {

            positionServo_encoder_a(-expect_angle, motor1,-1);
            positionServo_encoder_a(-expect_angle, motor2,1);
            CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, motor2->speedPID.output, 0, 0);
            motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
            osDelay(3);
            // if(( (motor1->encoderData.encoder_Angle)*(frac_EnR_MotorR) >= -expect_angle - STANDARD_ERROR ) && ((motor1->encoderData.encoder_Angle)*(frac_EnR_MotorR) <= -expect_angle + STANDARD_ERROR) && ((motor2->encoderData.encoder_Angle)*(frac_EnR_MotorR) <= -expect_angle + STANDARD_ERROR) && ((motor2->encoderData.encoder_Angle)*(frac_EnR_MotorR) >= -expect_angle - STANDARD_ERROR) )
            // {
            //   motor1->DJI_Rotate_Step ++;
            //   CanTransmit_DJI_5678(&hcan1,0,0,0,0);
            //   osDelay(500);
            // }
        } else {
            if (motor1->DJI_Rotate_OK == 1) {
                positionServo_encoder_a(-expect_angle, motor1,-1);
                positionServo_encoder_a(-expect_angle, motor2,1);
                CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, motor2->speedPID.output, 0, 0);
                motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
                osDelay(3);
            } else if (motor1->DJI_Rotate_OK == 0) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(500);
            }
        }
    }
}



void Chassis_Position_Servo_test_Final(DJI_t *motor1, DJI_t *motor2, int32_t present_position, int32_t next_position, uint8_t step)
{
    float expect_angle;
    float present_angle;
    expect_angle  = ((float)next_position / DISTANCE_PER_ROUND) * 360;
    present_angle = ((float)present_position / DISTANCE_PER_ROUND) * 360;

    if (motor1->DJI_Rotate_Step == step) {
        if (present_position != next_position) {

            positionServo_encoder_a(-expect_angle, motor1,-1);
            positionServo_encoder_a(-expect_angle, motor2,1);
            CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, motor2->speedPID.output, 0, 0);
            motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
            osDelay(2);
            if(( (motor1->encoderData.encoder_Angle)*(frac_EnR_MotorR) >= -expect_angle - STANDARD_ERROR_CHASSIS ) && ((motor1->encoderData.encoder_Angle)*(frac_EnR_MotorR) <= -expect_angle + STANDARD_ERROR_CHASSIS) && ((motor2->encoderData.encoder_Angle)*(frac_EnR_MotorR) <= -expect_angle + STANDARD_ERROR_CHASSIS) && ((motor2->encoderData.encoder_Angle)*(frac_EnR_MotorR) >= -expect_angle - STANDARD_ERROR_CHASSIS) )
            {
              motor1->DJI_Rotate_Step ++;
              CanTransmit_DJI_5678(&hcan1,0,0,0,0);
              osDelay(100);
            }
        } else {
            if (motor1->DJI_Rotate_OK == 1) {
                positionServo_encoder_a(-expect_angle, motor1,-1);
                positionServo_encoder_a(-expect_angle, motor2,1);
                CanTransmit_DJI_5678(&hcan1, motor1->speedPID.output, motor2->speedPID.output, 0, 0);
                motor1->DJI_Rotate_LastStep = motor1->DJI_Rotate_Step;
                osDelay(2);
            } else if (motor1->DJI_Rotate_OK == 0) {
                motor1->DJI_Rotate_Step++;
                CanTransmit_DJI_5678(&hcan1, 0, 0, 0, 0);
                osDelay(100);
            }
        }
    }
}
