/*包含DJI的初始化，DJI的Transmit，DJI的解码算法*/

#include "DJI.h"
#include "Thread_Start.h"

DJI_t hDJI[8];
// 使用DJI init前需要指定motorType
void DJI_Init()
{
    for (int i = 0; i < 8; i++) {
        hDJI[i].Chassis_ID = i;

        hDJI[i].encoderData.encoder_cnt      = 0;
        hDJI[i].encoderData.encoder_round    = 0;
        hDJI[i].encoderData.overflowNum      = 0;
        hDJI[i].encoderData.last_count       = 0;
        hDJI[i].encoderData.total_count      = 0;
        hDJI[i].encoderData.detect_count     = 0;
        hDJI[i].encoderData.encoder_Angle    = 0;
        hDJI[i].encoderData.encoder_Velocity = 0;
        hDJI[i].encoderData.encoder_test     = 0;

        hDJI[i].present_time_s = 0;
        hDJI[i].last_time_s    = 0;

        hDJI[i].BRI_Data.BRI_Angle          = 0;
        hDJI[i].BRI_Data.BRI_Angle_Velocity = 0;
        hDJI[i].BRI_Data.BRI_cnt            = 0;
        hDJI[i].BRI_Data.BRI_detect_count   = 0;
        hDJI[i].BRI_Data.BRI_Distance       = 0;
        hDJI[i].BRI_Data.BRI_last_count     = 0;
        hDJI[i].BRI_Data.BRI_overflowNum    = 0;
        hDJI[i].BRI_Data.BRI_round          = 0;
        hDJI[i].BRI_Data.BRI_Speed          = 0;
        hDJI[i].BRI_Data.BRI_total_count    = 0;

        hDJI[i].speedPID.KP        = 12;
        hDJI[i].speedPID.KI        = 0.2;
        hDJI[i].speedPID.KD        = 5;
        hDJI[i].speedPID.outputMax = 5000;

        // hDJI[i].speedPID.KP_e = 0.44;
        // hDJI[i].speedPID.KI_e = 0.001f;
        // hDJI[i].speedPID.KD_e = 0;
        hDJI[i].speedPID.KP_e      = 12.0f;
        hDJI[i].speedPID.KI_e      = 0.2f;
        hDJI[i].speedPID.KD_e      = 5.0f;
        hDJI[i].speedPID.outputMax = 5000.0;

        //原先数据

        // hDJI[i].posPID.KP = 80.0f;
        // hDJI[i].posPID.KI = 0.7f;
        // hDJI[i].posPID.KD = 4.0f;

        hDJI[i].posPID.KP = 9.0f;
        hDJI[i].posPID.KI = 0.0f;
        hDJI[i].posPID.KD = 0.0f;

        hDJI[i].posPID.KP_e = 7.0f;
        hDJI[i].posPID.KI_e = 0.00f;
        hDJI[i].posPID.KD_e = 0.0f;

        hDJI[i].posPID.outputMax = 8000.0;
        //			  hDJI[i].posPID.outputMin = 1500;
        hDJI[i].DJI_Rotate_OK       = 0;
        hDJI[i].DJI_Rotate_Step     = 1;
        hDJI[i].DJI_Rotate_LastStep = 0;
        hDJI[i].current_Angle       = 0;
        hDJI[i].current_Angle_rad   = 0;
        hDJI[i].Flag                = 1;

        if (hDJI[i].motorType == M3508) {
            hDJI[i].reductionRate = 3591.0f / 187.0f; // 2006减速比为36 3508减速比约为19
        } else if (hDJI[i].motorType == M2006) {
            hDJI[i].reductionRate = 36.0f;
        }

        hDJI[i].encoder_resolution = 8192.0f;
    }
}

static uint32_t TxMailbox;

void CanTransmit_DJI_1234(CAN_HandleTypeDef *hcanx, int16_t cm1_iq, int16_t cm2_iq, int16_t cm3_iq, int16_t cm4_iq)
{
    CAN_TxHeaderTypeDef TxMessage;

    TxMessage.DLC   = 0x08;
    TxMessage.StdId = 0x200;
    TxMessage.IDE   = CAN_ID_STD;
    TxMessage.RTR   = CAN_RTR_DATA;

    uint8_t TxData[8];
    TxData[0] = (uint8_t)(cm1_iq >> 8);
    TxData[1] = (uint8_t)cm1_iq;
    TxData[2] = (uint8_t)(cm2_iq >> 8);
    TxData[3] = (uint8_t)cm2_iq;
    TxData[4] = (uint8_t)(cm3_iq >> 8);
    TxData[5] = (uint8_t)cm3_iq;
    TxData[6] = (uint8_t)(cm4_iq >> 8);
    TxData[7] = (uint8_t)cm4_iq;
    while (HAL_CAN_GetTxMailboxesFreeLevel(hcanx) == 0);
    if (HAL_CAN_AddTxMessage(hcanx, &TxMessage, TxData, &TxMailbox) != HAL_OK) {
        Error_Handler(); // 如果CAN信息发送失败则进入死循环
    }
}

void CanTransmit_DJI_5678(CAN_HandleTypeDef *hcanx, int16_t cm5_iq, int16_t cm6_iq, int16_t cm7_iq, int16_t cm8_iq)
{
    CAN_TxHeaderTypeDef TxMessage;

    TxMessage.DLC   = 0x08;
    TxMessage.StdId = 0x1FF;
    TxMessage.IDE   = CAN_ID_STD;
    TxMessage.RTR   = CAN_RTR_DATA;

    uint8_t TxData[8];
    TxData[0] = (uint8_t)(cm5_iq >> 8);
    TxData[1] = (uint8_t)cm5_iq;
    TxData[2] = (uint8_t)(cm6_iq >> 8);
    TxData[3] = (uint8_t)cm6_iq;
    TxData[4] = (uint8_t)(cm7_iq >> 8);
    TxData[5] = (uint8_t)cm7_iq;
    TxData[6] = (uint8_t)(cm8_iq >> 8);
    TxData[7] = (uint8_t)cm8_iq;

    while (HAL_CAN_GetTxMailboxesFreeLevel(hcanx) == 0);
    if (HAL_CAN_AddTxMessage(hcanx, &TxMessage, TxData, &TxMailbox) != HAL_OK) {
        Error_Handler(); // 如果CAN信息发送失败则进入死循环
    }
}

void Encoder_Update(DJI_t *motor)
{
    motor->encoderData.encoder_cnt = __HAL_TIM_GetCounter(&htim4);
    motor->encoderData.total_count = motor->encoderData.encoder_cnt + motor->encoderData.overflowNum * ENCODER_RELOADVALUE; // test angle
                                                                                                                            //    motor->encoderData.encoder_test ++;
    if (motor->encoderData.last_count - motor->encoderData.total_count > 50000)                                             //
    {
        motor->encoderData.overflowNum++;
        motor->encoderData.total_count = motor->encoderData.encoder_cnt + motor->encoderData.overflowNum * ENCODER_RELOADVALUE;
    } else if (motor->encoderData.total_count - motor->encoderData.last_count > 50000) //
    {
        motor->encoderData.overflowNum--;
        motor->encoderData.total_count = motor->encoderData.encoder_cnt + motor->encoderData.overflowNum * ENCODER_RELOADVALUE;
    }
    motor->encoderData.encoder_Angle    = (((float)motor->encoderData.total_count) / RELOAD_VALUE) * 360;
    motor->encoderData.encoder_Velocity = (((float)motor->encoderData.total_count - (float)motor->encoderData.last_count) / RELOAD_VALUE) * 333.333;
    // printf("%d,\t%d,\t%d,\t%f,\t%f\n",hDJI[4].encoderData.encoder_cnt,hDJI[4].encoderData.total_count,hDJI[4].encoderData.last_count,hDJI[4].encoderData.encoder_Angle,hDJI[4].encoderData.encoder_Velocity);
    motor->encoderData.last_count = motor->encoderData.total_count; //
                                                                    // last = motor1.motor_last_count;
}

void Encoder_Update_BRI(DJI_t *motor)
{
    motor->BRI_Data.BRI_cnt         = __HAL_TIM_GetCounter(&htim2);
    motor->BRI_Data.BRI_total_count = motor->BRI_Data.BRI_cnt + motor->BRI_Data.BRI_overflowNum * ENCODER_RELOADVALUE; // test angle
    if (motor->BRI_Data.BRI_last_count - motor->BRI_Data.BRI_total_count > 50000)                                      //
    {
        motor->BRI_Data.BRI_overflowNum++;
        motor->BRI_Data.BRI_total_count = motor->BRI_Data.BRI_cnt + motor->BRI_Data.BRI_overflowNum * ENCODER_RELOADVALUE; // test angle
    } else if (motor->BRI_Data.BRI_total_count - motor->BRI_Data.BRI_last_count > 50000)                                           //
    {
        motor->BRI_Data.BRI_overflowNum--;
        motor->BRI_Data.BRI_total_count = motor->BRI_Data.BRI_cnt + motor->BRI_Data.BRI_overflowNum * ENCODER_RELOADVALUE; // test angle
    }
    motor->BRI_Data.BRI_Distance = ((float)motor->BRI_Data.BRI_total_count) / BRI_RELOAD_VALUE;                                                  // mm
    motor->BRI_Data.BRI_Speed    = (((float)motor->BRI_Data.BRI_total_count - (float)motor->BRI_Data.BRI_last_count) / BRI_RELOAD_VALUE) * 1000; // mm per s

    motor->BRI_Data.BRI_Angle          = (motor->BRI_Data.BRI_Distance / (2 * BRI_PI * R)) * 360.0;
    motor->BRI_Data.BRI_Angle_Velocity = (motor->BRI_Data.BRI_Speed) / (2 * BRI_PI * R);

    motor->BRI_Data.BRI_last_count = motor->BRI_Data.BRI_total_count;
    // last = motor1.motor_last_count;
}

void DJI_Update(DJI_t *motor, uint8_t *fdbData)
{
    /*  反馈信息计算  */
    motor->FdbData.RotorAngle_0_360 = (fdbData[0] << 8 | fdbData[1]) * 360.0f / motor->encoder_resolution; /* unit:degree*/
    motor->FdbData.rpm              = (int16_t)(fdbData[2] << 8 | fdbData[3]);                             /* unit:rom   */
    motor->FdbData.current          = (int16_t)(fdbData[4] << 8 | fdbData[5]);
    /*  计算数据处理  */
    /*  更新反馈速度/位置  */
    motor->Calculate.RotorAngle_0_360_Log[LAST] = motor->Calculate.RotorAngle_0_360_Log[NOW];
    motor->Calculate.RotorAngle_0_360_Log[NOW]  = motor->FdbData.RotorAngle_0_360;
    /* 电机圈数更新        */
    if (motor->Calculate.RotorAngle_0_360_Log[NOW] - motor->Calculate.RotorAngle_0_360_Log[LAST] > (180.0f))
        motor->Calculate.RotorRound--;
    else if (motor->Calculate.RotorAngle_0_360_Log[NOW] - motor->Calculate.RotorAngle_0_360_Log[LAST] < -(180.0))
        motor->Calculate.RotorRound++;
    /* 电机输出轴角度      */
    motor->AxisData.AxisAngle_inDegree = motor->Calculate.RotorRound * 360.0f;
    motor->AxisData.AxisAngle_inDegree += motor->Calculate.RotorAngle_0_360_Log[NOW] - motor->Calculate.RotorAngle_0_360_OffSet;
    motor->AxisData.AxisAngle_inDegree /= motor->reductionRate;
    // motor->AxisData.AxisAngle_inDegree += 6;//消除固定误差

    motor->AxisData.AxisVelocity    = motor->FdbData.rpm / motor->reductionRate;
    motor->tripod_position          = (motor->AxisData.AxisAngle_inDegree * 6.28) / 15.652;
    motor->Calculate.RotorAngle_all = motor->Calculate.RotorRound * 360 + motor->Calculate.RotorAngle_0_360_Log[NOW] - motor->Calculate.RotorAngle_0_360_OffSet;
}

void get_dji_offset(DJI_t *motor, uint8_t *fdbData)
{
    motor->FdbData.RotorAngle_0_360             = (fdbData[0] << 8 | fdbData[1]) * 360.0f / motor->encoder_resolution;
    motor->Calculate.RotorAngle_0_360_Log[LAST] = motor->FdbData.RotorAngle_0_360;
    motor->Calculate.RotorAngle_0_360_Log[NOW]  = motor->Calculate.RotorAngle_0_360_Log[LAST];

    motor->Calculate.RotorAngle_0_360_OffSet = motor->FdbData.RotorAngle_0_360;
}

HAL_StatusTypeDef DJI_CanMsgDecode(uint32_t Stdid, uint8_t *fdbData)
{
    int i = Stdid - 0x201;
    if (i >= 0 && i < 8) {
        if (hDJI[i].FdbData.msg_cnt < 50) {
            get_dji_offset(&hDJI[i], fdbData);
            hDJI[i].FdbData.msg_cnt++;
        } else {
            DJI_Update(&hDJI[i], fdbData);
        }
        return HAL_OK;
    }
    return HAL_ERROR;
}
