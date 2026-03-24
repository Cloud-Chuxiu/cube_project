/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-6 11:40:30
 * @LastEditors: ChenXuanyu
 * @LastEditTime: 2025-04-6 11:40:50
 * @FilePath: UserCode\Component\Claw\Claw.c
 * @Brief: 
 * 
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved. 
 */

#include "Thread_Start.h"

ClawLCS clcs;
ClawSpider cspider;

void FT_Claw_Lift(FT_STS_t *STS_t, float position,uint8_t step)//毫米
{
    float angle;
    angle = LENGTH_TO_ROUND * position;

    if(STS_t->FT_Type == TopClaw ){
        if(STS_t->Step == step)
        {
            WritePosEx(STS_t,-(int16_t)angle,2400,50);
            STS_t->LastStep = STS_t->Step;
            if(fabs(STS_t->position-(-angle))<=40)
            {
                STS_t->Step ++;
                osDelay(500);
            }
        }    
    }
    else if(STS_t->FT_Type == BottomClaw){
        if(STS_t->Step == step)
        {
            WritePosEx(STS_t,((int16_t)angle),2400,50);
            STS_t->LastStep = STS_t->Step;
            if(fabs(STS_t->position-(angle))<=40)
            {
                STS_t->Step ++;
                osDelay(500);
            }
        }
    }

}

void FT_Claw_Lift_Final(FT_STS_t *STS_t, float pre_position,float position,uint8_t step)//毫米
{
    float angle;
    uint32_t delay_time;

    float present_time_ms;
    float first_time_ms;
    float current_time_ms;

    float present_time_ms_B;
    float first_time_ms_B;
    float current_time_ms_B;

    static TickType_t present_ticks;
    static TickType_t first_ticks;

    static TickType_t present_ticks_B;
    static TickType_t first_ticks_B;

    angle = LENGTH_TO_ROUND * position;
    delay_time = fabs(position-pre_position)*6.6 + 300;

    if(STS_t->FT_Type == TopClaw ){
        if(STS_t->Step == step)
        {
            if (STS_t->LastStep != STS_t->Step) // 检测跳变沿
            {
                first_ticks = xTaskGetTickCount();
            }
            present_ticks   = xTaskGetTickCount();
            first_time_ms   = ((float)first_ticks) * portTICK_PERIOD_MS;
            present_time_ms = ((float)present_ticks) * portTICK_PERIOD_MS;

            current_time_ms = present_time_ms - first_time_ms;

            STS_t->present_time_ms = present_time_ms;
            STS_t->last_time_ms = first_time_ms;

            WritePosEx(STS_t, -(int16_t)angle, 2400, 50);
            STS_t->LastStep = STS_t->Step;
            if(current_time_ms >= delay_time)
            {
                if(STS_t->Step == STS_t->Flag + 1){
                    osDelay(300);
                }
                STS_t->Step ++;
            }
        }    
    }
    else if(STS_t->FT_Type == BottomClaw){
        if(STS_t->Step == step)
        {
           if (STS_t->LastStep != STS_t->Step) // 检测跳变沿
            {
                first_ticks_B = xTaskGetTickCount();
            }
            present_ticks_B   = xTaskGetTickCount();
            first_time_ms_B   = ((float)first_ticks_B) * portTICK_PERIOD_MS;
            present_time_ms_B = ((float)present_ticks_B) * portTICK_PERIOD_MS;

            current_time_ms_B = present_time_ms_B - first_time_ms_B;

            STS_t->present_time_ms = present_time_ms_B;
            STS_t->last_time_ms = first_time_ms_B;
            WritePosEx(STS_t,((int16_t)angle),2400,50);
            STS_t->LastStep = STS_t->Step;
            if(current_time_ms_B >= delay_time)
            {
                STS_t->Step ++;
            }
            
        }
    }

}


void Claw_Spider(uint16_t action)
{
    if(action == Open)
    {
        cspider.Claw_spider_state = 1;
    }else if(action == Closure)
    {
        cspider.Claw_spider_state = 0;
    }else
    {
        cspider.Claw_spider_state = 2;
    }
    __HAL_TIM_SetCompare(&htim3,TIM_CHANNEL_1,action);
}

void Claw_LCS(uint16_t action)
{

    if(action == OPEN)
    {
        clcs.Claw_lcs_state = 1;
    }else
    {
        clcs.Claw_lcs_state = 0;
    }
    HAL_GPIO_WritePin(CIN1_GPIO_Port,CIN1_Pin,action);
    HAL_GPIO_WritePin(CIN2_GPIO_Port,CIN2_Pin,1-action);
}


void Claw_Init()
{
    clcs.Claw_lcs_state = 0;
    cspider.Claw_spider_state = 0;
}
// void Tripod_Position_Servo(DJI_t *motor,int16_t present_position,int16_t next_position,uint8_t step)
// {
//   float expect_position ;
//   float expect_angle ;
//   expect_position = next_position * UNIT_DISTANCE ;
//   expect_angle = (expect_position / PITCH) * GEAR_ANGLE;
//   if (motor->DJI_Rotate_Step == step)
//   {
//     positionServo(expect_angle ,motor);
//     CanTransmit_DJI_1234(&hcan1,motor->speedPID.output,0,0,0);
//     osDelay(4);
//     if(( motor->tripod_position >= expect_position - STANDARD_ERROR ) && (motor->tripod_position <= expect_position + STANDARD_ERROR) ) 
//     {
//       motor->DJI_Rotate_Step ++;
//       CanTransmit_DJI_1234(&hcan1,0,0,0,0);
//       osDelay(400);
//     }
//   }
  


// }