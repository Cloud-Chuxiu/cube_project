#ifndef DJI_H
#define DJI_H

#ifdef __cplusplus
extern "C"
{
#endif
#include "can.h"
#include "tim.h"

#define LAST 0
#define NOW 1
#define ENCODER_RELOADVALUE 65535
#define RELOAD_VALUE 4000.0
#define BRI_RELOAD_VALUE 13.0
#define BRI_PI 3.1416
#define R 30.00
#define frac_EnR_MotorR 1.061033

typedef struct{
    float KP;											//PID参数P
    float KI;											//PID参数I
    float KD;											//PID参数D
    float KP_e;
    float KI_e;
    float KD_e;
    float fdb;											//PID反馈值
    float ref;											//PID目标值
    float integral;                                      //积分项
    float cur_error;									//当前误差
    float error[2];										//前两次误差
    float output;										//输出值
    float outputMax;									//最大输出值的绝对值
	  float outputMin;                  //最小输出值的绝对值用于防抖

}PID_t;

typedef enum{
    M3508 = 0,
    M2006
}DJI_e;

typedef struct 
{
    uint32_t encoder_cnt;    //编码器读取脉冲数量
    int encoder_round;       //从动轮转动圈数
    int total_count;
    int last_count;
    int detect_count;
    int overflowNum;         //溢出数量   
    float encoder_Angle;     //从动轮轴转动角度   
    float encoder_Velocity;  //从动轮轴转速 rpm
    uint32_t encoder_test;
}Encoder;



typedef struct 
{
    uint32_t BRI_cnt;    //编码器读取脉冲数量
    int BRI_round;       //从动轮转动圈数
    int BRI_total_count;
    int BRI_last_count;
    int BRI_detect_count;
    int BRI_overflowNum;         //溢出数量   
    float BRI_Angle;     //从动轮轴转动角度   
    float BRI_Angle_Velocity;  //从动轮轴转速 rpm
    float BRI_Distance;
    float BRI_Speed;

    

}Encoder_BRI;

typedef struct {

    DJI_e motorType;

    struct{
        int     msg_cnt;								// 收到消息数
        float   RotorAngle_0_360;						// 电机转子角度 单位 度° 范围0~360
        float   rpm;									// 电机转子速度，单位 rpm
        float   current;								// 电机转矩电流
    }FdbData; 

    struct{
        float     RotorAngle_all;						// 电机总角度 单位 度° 范围-inf~inf
        float     RotorAngle_0_360_Log[2];				// NOW->电机当前位置0~360 LAST->电机上一次更新位置0~360
        float     RotorAngle_0_360_OffSet;				// 电机机械角度偏移量 单位 度°
        int       RotorRound;							// 电机转的圈数
    }Calculate;
    struct{    
        float     AxisAngle_inDegree;					// 电机轴输出角度 单位 度°
        float     AxisVelocity;							// 电机轴输出速度 单位 rpm
    }AxisData;

    Encoder encoderData;
    Encoder_BRI BRI_Data;

    
    float reductionRate;								// 减速比
    float encoder_resolution;							// 编码器分辨率
    float tripod_position;                              // 云台位置
    float current_Angle;
    float current_Angle_rad;


    float present_time_s;
    float last_time_s;

    PID_t speedPID;
    PID_t posPID;

    uint8_t DJI_Rotate_OK;
    uint8_t DJI_Rotate_Step;
    uint8_t DJI_Rotate_LastStep;
    uint8_t Chassis_ID;                                 //底盘ID
    uint16_t Flag;
    
    
}DJI_t;

extern DJI_t hDJI[8];

void CanTransmit_DJI_1234(CAN_HandleTypeDef *hcanx, int16_t cm1_iq, int16_t cm2_iq, int16_t cm3_iq, int16_t cm4_iq);
void CanTransmit_DJI_5678(CAN_HandleTypeDef *hcanx, int16_t cm5_iq, int16_t cm6_iq, int16_t cm7_iq, int16_t cm8_iq);

void DJI_Init(void);
void Encoder_Update(DJI_t *motor);
void Encoder_Update_BRI(DJI_t *motor);

HAL_StatusTypeDef DJI_CanMsgDecode(uint32_t Stdid, uint8_t* fdbData);
#ifdef __cplusplus
}
#endif



#endif
