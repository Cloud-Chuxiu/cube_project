#ifndef _CACULATE_H__
#define _CACULATE_H__
#ifdef __cplusplus
extern "C" {
#endif
#include "DJI.h"

void positionServo(float ref, DJI_t *motor);
void positionServo_encoder(float ref, DJI_t *motor);
void positionServo_encoder_a(float ref, DJI_t *motor, int8_t pose);
void positionServo_BRI(float ref, DJI_t *motor);
void speedServo(float ref, DJI_t *motor);
void PID_Calc_encoder(PID_t *pid);
void PID_Calc_encoder_p(PID_t *pid);
void PID_Calc_encoder_B(PID_t *pid);

void positionServo_BRI_Final(float ref, DJI_t *motor);

void VelocityPlanning(float initialAngle, float maxAngularVelocity, float AngularAcceleration, float targetAngle, float currentTime, volatile float *currentAngle);
#ifdef __cplusplus
}
#endif

#endif
