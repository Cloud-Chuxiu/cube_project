#include "control.h"


void delay_us(uint16_t us)
{
    uint16_t counter = 0;
    __HAL_TIM_SetAutoreload(&htim2, us);   //设定 ARR值
    __HAL_TIM_SetCounter(&htim2, counter);  //初始化CNT
    HAL_TIM_Base_Start(&htim2);             //启动计时器
    while(counter != us) 
    {
        counter = __HAL_TIM_GetCounter(&htim2); // 获取定时器当前计数
    }   
    HAL_TIM_Base_Stop(&htim2); //停止定时器
}

void timer_init()
{
    __HAL_TIM_SetAutoreload(&htim1,10000-1);
    __HAL_TIM_SetCounter(&htim1,0);
    HAL_TIM_Base_Start_IT(&htim1);
}


