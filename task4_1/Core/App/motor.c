#include "motor.h"

void Motor_Init(Motor_t *motor)
{
       motor->motor_dir = CLOCKWISE;
       motor->pid_flag = 0;
       motor->speed_flag = 0;
       motor->dutyfactor = 0;
       motor->is_enable = 0;
       motor->actual_speed = 0;
       motor->overflowNum = 0;
       motor->total_count = 0;
       motor->last_count = 0;
       PID_init(&motor->motor_pospid);
       PID_init(&motor->motor_speedpid);
       motor->TIM_PWMHandle = htim1;
       motor->TIM_EncoderHandle = htim2;
       motor->TIM_PWM_CH = TIM_CHANNEL_1;
       motor->TIM_Encoder_CH1 = TIM_CHANNEL_1;
       motor->TIM_Encoder_CH2 = TIM_CHANNEL_2;
}

void Motor_Enable(Motor_t *motor)
{
    motor->is_enable = 1;
}

void Motor_Disable(Motor_t *motor)
{
    motor->is_enable = 0;
}

void positionServo(float ref, Motor_t *motor)
{
    motor->motor_pospid.ref = ref;
    motor->motor_pospid.fdb = motor->actual_angle;
    PID_Calc(&motor->motor_pospid);

    motor->motor_speedpid.ref = motor->motor_pospid.output;
    motor->motor_pospid.fdb = motor->actual_speed;
    PID_Calc(&motor->motor_speedpid);
    
    if(motor->motor_speedpid.output > 0)
    {
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1 ,motor->motor_speedpid.output);
    }
    if(motor->motor_speedpid.output < 0)
    {
        HAL_GPIO_TogglePin(GPIOA, AIN1_Pin);
        HAL_GPIO_TogglePin(GPIOA, AIN2_Pin);
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1 ,-motor->motor_speedpid.output);
    }
    float
}

float get_angle(float pre_angle, uint8_t dir)
{
    uint32_t raw_angle = __HAL_TIM_GET_COUNTER(&htim2);
    uint32_t d_angle = raw_angle - (uint32_t)pre_angle;
    if(dir == CLOCKWISE)
    {
        pre_angle += d_angle;
    }
    else if(dir == ANTI_CLOCKWISE)
    {
        pre_angle -= d_angle;
    }
}

