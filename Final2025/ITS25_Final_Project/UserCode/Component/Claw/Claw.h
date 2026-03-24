/*
 * @Author: ChenXuanyu
 * @Date: 2025-04-6 11:40:30
 * @LastEditors: ChenXuanyu
 * @LastEditTime: 2025-04-6 11:40:50
 * @FilePath: UserCode\Component\Claw\Claw.h
 * @Brief: 
 * 
 * Copyright (c) 2025 by ChenXuanyu, All Rights Reserved. 
 */
#ifndef __CLAW_H__
#define __CLAW_H__


#include "Thread_Start.h"

#define LENGTH_TO_ROUND 15.52333
#define OPEN 1
#define CLOSE 0

typedef enum{
    Closure = 125,
    Open = 88,
    Clip = 110,

}Spider_Claw;

typedef struct Claw_lcs
{
    uint8_t Claw_lcs_state;
}ClawLCS;


typedef struct Claw_Spider
{
    uint8_t Claw_spider_state;
}ClawSpider;


extern ClawLCS clcs;
extern ClawSpider cspider;

void Claw_Init();


void FT_Claw_Lift(FT_STS_t *STS_t, float position,uint8_t step);//毫米
void FT_Claw_Lift_Final(FT_STS_t *STS_t, float pre_position,float position,uint8_t step);
void Claw_Spider(uint16_t action);
void Claw_LCS(uint16_t action);


#endif // !__CLAW_H__