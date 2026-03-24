#include "Thread_Start.h"
shelf_data shelf[6];
stack_data stack[6];
Action_data action[4];
shelf_data real_shelf[6];
stack_data real_stack[6];
void FirstAction()
{
    Claw_LCS(OPEN);
    clcs.Claw_lcs_state = 1;
    Claw_Spider(Closure);
}

void FirstAction_test()
{
    Claw_LCS(OPEN);
    Claw_Spider(Open);
}

void Action_test(uint8_t argument)
{

    if (argument == 0) {
        Chassis_Position_Servo_test(&hDJI[4], &hDJI[5], 0, 500, 1);
        if (hDJI[0].DJI_Rotate_Step == 1) {
            hDJI[4].DJI_Rotate_OK == 1;
        }
        if ((hDJI[0].DJI_Rotate_Step == 2) && (hDJI[0].DJI_Rotate_LastStep == 1)) {
            hDJI[4].DJI_Rotate_OK == 0;
        }
        Chassis_Position_Servo_test(&hDJI[4], &hDJI[5], 500, 500, 2);
        Chassis_Position_Servo_test(&hDJI[4], &hDJI[5], 500, 1000, 3);
        Chassis_Position_Servo_test(&hDJI[4], &hDJI[5], 1000, 800, 4);
        Chassis_Position_Servo_test(&hDJI[4], &hDJI[5], 800, -500, 5);
        if ((hDJI[0].DJI_Rotate_Step == 2) && (hDJI[0].DJI_Rotate_LastStep == 2)) {
            hDJI[4].DJI_Rotate_OK == 1;
        }
        Chassis_Position_Servo_test(&hDJI[4], &hDJI[5], -500, -500, 6);

        if ((MI_Motor.MI_Rotate_Step >= 2) && (hDJI[0].DJI_Rotate_Step >= 3)) {
            Chassis_Position_Servo_test(&hDJI[4], &hDJI[5], -500, 0, 7);
        }

    } else if (argument == 1) {
        if (hDJI[4].DJI_Rotate_Step >= 5) {
            Tripod_Angle_Servo_Final(&MI_Motor, ZERO, QUARTER, 1);
            if (hDJI[0].DJI_Rotate_Step >= 3) {
                Tripod_Angle_Servo_Final(&MI_Motor, QUARTER, N_QUARTER, 2);
            }
        }

    } else if (argument == 2) {
        Tripod_Position_Servo(&hDJI[0], MID_SHELF, LEFT_SHELF, 1);
        if (hDJI[4].DJI_Rotate_Step >= 5) {
            Tripod_Position_Servo(&hDJI[0], LEFT_SHELF, STACK_A, 2);
            if (MI_Motor.MI_Rotate_Step >= 2) {
                Tripod_Position_Servo(&hDJI[0], STACK_A, MID_SHELF, 3);
            }
        }
    }
}

void Action_Move(shelf_data *shelf_up, shelf_data *shelf_down, stack_data *stack_for_up, stack_data *stack_for_down, Action_data *action, uint8_t argument, uint8_t Step)
{
    if (action->Step == Step) // 没执行完
    {
        if (argument == CHASSIS) {

            if ((h_FT_STS[BottomClaw].Step >= h_FT_STS[BottomClaw].Flag + 1) || (Step >= 2)) {
                if (Step == 1) {
                    Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], 0, shelf_up->y - 300, hDJI[4].Flag);                     // 行走到提前预留好的位置
                    Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], shelf_up->y - 300, shelf_up->y - 300, hDJI[4].Flag + 1); // 在飞特舵机上升完成之前锁紧电机
                    Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], shelf_up->y - 300, shelf_up->y, hDJI[4].Flag + 2);
                } else {
                    Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], 0, shelf_up->y, hDJI[4].Flag); // 直接走到目标位置
                    if (hDJI[4].DJI_Rotate_Step == hDJI[4].Flag + 1) {
                        hDJI[4].DJI_Rotate_LastStep = hDJI[4].Flag + 2;
                        hDJI[4].DJI_Rotate_Step     = hDJI[4].Flag + 3;
                    }
                }

                // 抓取结束
                if (/*(h_FT_STS[BottomClaw].Step >= h_FT_STS[BottomClaw].Flag + 2) &&*/ (h_FT_STS[TopClaw].Step >= h_FT_STS[TopClaw].Flag + 2)) {
                    if ((hDJI[0].DJI_Rotate_Step <= hDJI[0].Flag + 1) || ((hDJI[0].DJI_Rotate_Step <= hDJI[0].Flag + 2) && (shelf_up->x == 0))) {
                        hDJI[0].DJI_Rotate_OK = 0; // 横移锁紧解除，但是需要延时更久
                    }
                    Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], shelf_up->y, -400, hDJI[4].Flag + 3);
                    if (MI_Motor.MI_Rotate_Step >= MI_Motor.Flag + 1) {
                        Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], -400, stack_for_down->y, hDJI[4].Flag + 4);
                        Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], stack_for_down->y, stack_for_down->y, hDJI[4].Flag + 5); // 运动到y位置并锁紧
                        // 第一个箱子放置完毕
                        if (h_FT_STS[BottomClaw].Step >= h_FT_STS[BottomClaw].Flag + 4) {
                            if (stack_for_down->angle == stack_for_up->angle) {
                                if (hDJI[4].DJI_Rotate_Step == hDJI[4].Flag + 6) {
                                    hDJI[4].DJI_Rotate_OK = 0;
                                } // 如果小米电机不需要旋转
                                Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], stack_for_down->y, stack_for_down->y, hDJI[4].Flag + 6); // 运动到适合转动的位置
                            } else {
                                Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], stack_for_down->y, -400, hDJI[4].Flag + 6); // 运动到适合转动的位置
                            }
                            // 转动完毕
                            if (MI_Motor.MI_Rotate_Step >= MI_Motor.Flag + 2) {
                                Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], -400, stack_for_up->y, hDJI[4].Flag + 7);
                                Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], stack_for_up->y, stack_for_up->y, hDJI[4].Flag + 8); // 锁死，等待解锁命令
                                if ((h_FT_STS[TopClaw].Step >= h_FT_STS[TopClaw].Flag + 4) && (h_FT_STS[BottomClaw].Step >= h_FT_STS[BottomClaw].Flag + 6)) {
                                    if (Step != 3) {
                                        Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], stack_for_up->y, 0, hDJI[4].Flag + 9); // 放完咯，回位
                                    } else {
                                        Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], stack_for_up->y, 1200, hDJI[4].Flag + 9); // 放完咯，回位
                                    }
                                }
                            }
                        }
                    }
                }
            }

        } else if (argument == TRIPOD_DJI) {
            // 如果夹爪离地
            if ((h_FT_STS[BottomClaw].Step >= h_FT_STS[BottomClaw].Flag + 1) || (Step >= 2)) {
                Tripod_Position_Servo_test_Final(&hDJI[0], 0, shelf_up->x, hDJI[0].Flag);
                Tripod_Position_Servo_test_Final(&hDJI[0], shelf_up->x, shelf_up->x, hDJI[0].Flag + 1);
                // 解除锁死后回到中间位置
                Tripod_Position_Servo_test_Final(&hDJI[0], shelf_up->x, 0, hDJI[0].Flag + 2);
                // 如果云台已经转完了
                if (MI_Motor.MI_Rotate_Step >= MI_Motor.Flag + 1) {
                    Tripod_Position_Servo_test_Final(&hDJI[0], 0, stack_for_down->x, hDJI[0].Flag + 3);
                    Tripod_Position_Servo_test_Final(&hDJI[0], stack_for_down->x, stack_for_down->x, hDJI[0].Flag + 4); // 锁死，等待解锁命令
                    if (h_FT_STS[BottomClaw].Step >= h_FT_STS[BottomClaw].Flag + 4) {
                        if (stack_for_down->angle == stack_for_up->angle) {
                            if (hDJI[0].DJI_Rotate_Step == hDJI[0].Flag + 5) {
                                hDJI[0].DJI_Rotate_OK = 0;
                            } // 如果小米电机不需要旋转
                            Tripod_Position_Servo_test_Final(&hDJI[0], stack_for_down->x, stack_for_down->x, hDJI[0].Flag + 5); // 准备第二个放置
                        } else {
                            Tripod_Position_Servo_test_Final(&hDJI[0], stack_for_down->x, 0, hDJI[0].Flag + 5); // 准备第二个放置
                        }
                        // 转动完毕
                        if (MI_Motor.MI_Rotate_Step >= MI_Motor.Flag + 2) {
                            Tripod_Position_Servo_test_Final(&hDJI[0], 0, stack_for_up->x, hDJI[0].Flag + 6);
                            Tripod_Position_Servo_test_Final(&hDJI[0], stack_for_up->x, stack_for_up->x, hDJI[0].Flag + 7); // 锁死，等待解锁命令
                            // 第二个箱子放置完成
                            if ((h_FT_STS[TopClaw].Step >= h_FT_STS[TopClaw].Flag + 4) && (h_FT_STS[BottomClaw].Step >= h_FT_STS[BottomClaw].Flag + 6)) {
                                Tripod_Position_Servo_test_Final(&hDJI[0], stack_for_up->x, 0, hDJI[0].Flag + 8); // 放完咯，回位
                            }
                        }
                    }
                }
            }

        } else if (argument == FT_CLAW) {
            // 如果是第一步
            if ((h_FT_STS[TopClaw].Flag == 1) && (h_FT_STS[BottomClaw].Flag == 1)) {
                FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 0, shelf_up->z, h_FT_STS[TopClaw].Flag);
                FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 0, shelf_down->z, h_FT_STS[BottomClaw].Flag);
                // 底下的夹爪离开地面
                if ((h_FT_STS[BottomClaw].LastStep == h_FT_STS[BottomClaw].Flag) && (h_FT_STS[BottomClaw].Step == h_FT_STS[BottomClaw].Flag + 1) && (h_FT_STS[TopClaw].Step == h_FT_STS[TopClaw].Flag)) {
                    Claw_Spider(Open);         ///////////////////////////////////////////////////
                    hDJI[4].DJI_Rotate_OK = 1; // 锁紧
                    hDJI[0].DJI_Rotate_OK = 1;
                    osDelay(500);
                }
            } else {
                // 不是第一步
                FT_Claw_Lift_Final(&h_FT_STS[TopClaw], stack_for_up->z_High + 200, shelf_up->z, h_FT_STS[TopClaw].Flag);    //
                FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], shelf_down->z + 253.0, shelf_down->z, h_FT_STS[BottomClaw].Flag); //
                hDJI[0].DJI_Rotate_OK = 1;                                                                                  // 横移锁紧
            }
            if ((h_FT_STS[TopClaw].LastStep == h_FT_STS[TopClaw].Flag) && (h_FT_STS[TopClaw].Step == h_FT_STS[TopClaw].Flag + 1) && ((hDJI[0].DJI_Rotate_Step <= hDJI[0].Flag + 1) || ((hDJI[0].DJI_Rotate_Step <= hDJI[0].Flag + 2) && (shelf_up->x == 0)))) {
                hDJI[4].DJI_Rotate_OK = 0; // 飞特舵机转完了，解除锁紧
            }

            if ((hDJI[4].DJI_Rotate_LastStep == hDJI[4].Flag + 2) && (hDJI[4].DJI_Rotate_Step == hDJI[4].Flag + 3)) { // Y方向走到了，开始夹取
                Claw_Spider(Clip);                                                                                    // 爪子夹取；
                Claw_LCS(CLOSE);
                osDelay(500);
            }
            // 夹取后夹爪上升
            if ((hDJI[4].DJI_Rotate_Step == hDJI[4].Flag + 3) && (clcs.Claw_lcs_state == 0)) {
                FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], shelf_down->z, shelf_down->z + 253.0, h_FT_STS[BottomClaw].Flag + 1);
            }

            if ((hDJI[4].DJI_Rotate_Step == hDJI[4].Flag + 3) && (cspider.Claw_spider_state == 2)) {
                FT_Claw_Lift_Final(&h_FT_STS[TopClaw], shelf_up->z, shelf_up->z + 75.0, h_FT_STS[TopClaw].Flag + 1);
            }

            if ((hDJI[4].DJI_Rotate_Step >= hDJI[4].Flag + 5) && (hDJI[0].DJI_Rotate_Step >= hDJI[0].Flag + 4)) {
                if (stack_for_down->set_OK == 0) { // 不叠放
                    FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], shelf_down->z + 253.0, stack_for_down->z_Low, h_FT_STS[BottomClaw].Flag + 2);
                    if ((h_FT_STS[BottomClaw].LastStep == h_FT_STS[BottomClaw].Flag + 2) && (h_FT_STS[BottomClaw].Step == h_FT_STS[BottomClaw].Flag + 3)) {
                        Claw_LCS(OPEN);
                        osDelay(500);
                    }
                    FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], stack_for_down->z_Low, shelf_down->z + 253.0, h_FT_STS[BottomClaw].Flag + 3);
                    if ((h_FT_STS[BottomClaw].LastStep == h_FT_STS[BottomClaw].Flag + 3) && (h_FT_STS[BottomClaw].Step == h_FT_STS[BottomClaw].Flag + 4)) {
                        // 第一个箱子放置完毕，解除锁紧
                        hDJI[0].DJI_Rotate_OK = 0;
                        hDJI[4].DJI_Rotate_OK = 0;
                        osDelay(500);
                        stack_for_down->set_OK = 1;
                    }

                } else if ((stack_for_down->set_OK == 1) && (h_FT_STS[BottomClaw].Step <= h_FT_STS[BottomClaw].Flag + 3)) { // 叠放
                    FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], shelf_down->z + 253.0, stack_for_down->z_Low_Folded, h_FT_STS[BottomClaw].Flag + 2);
                    if ((h_FT_STS[BottomClaw].LastStep == h_FT_STS[BottomClaw].Flag + 2) && (h_FT_STS[BottomClaw].Step == h_FT_STS[BottomClaw].Flag + 3)) {
                        Claw_LCS(OPEN);
                        osDelay(500);
                    }
                    FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], stack_for_down->z_Low_Folded, shelf_down->z + 253.0, h_FT_STS[BottomClaw].Flag + 3);
                    if ((h_FT_STS[BottomClaw].LastStep == h_FT_STS[BottomClaw].Flag + 3) && (h_FT_STS[BottomClaw].Step == h_FT_STS[BottomClaw].Flag + 4)) {
                        // 第一个箱子放置完毕，解除锁紧
                        hDJI[0].DJI_Rotate_OK = 0;
                        hDJI[4].DJI_Rotate_OK = 0;
                        osDelay(500);
                        stack_for_down->set_OK = 1;
                    }
                }

                if ((hDJI[4].DJI_Rotate_Step >= hDJI[4].Flag + 8) && (hDJI[0].DJI_Rotate_Step >= hDJI[0].Flag + 7)) {
                    if (stack_for_up->set_OK == 0) {
                        FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], shelf_down->z + 253.0, shelf_down->z + 10, h_FT_STS[BottomClaw].Flag + 4);
                        FT_Claw_Lift_Final(&h_FT_STS[TopClaw], shelf_up->z + 75.0, stack_for_up->z_High, h_FT_STS[TopClaw].Flag + 2);
                        if ((h_FT_STS[TopClaw].LastStep == h_FT_STS[TopClaw].Flag + 2) && (h_FT_STS[TopClaw].Step == h_FT_STS[TopClaw].Flag + 3)) {
                            Claw_Spider(Open);
                            osDelay(500);
                        }
                        FT_Claw_Lift_Final(&h_FT_STS[TopClaw], stack_for_up->z_High, stack_for_up->z_High + 200, h_FT_STS[TopClaw].Flag + 3); // 150待定
                        if ((h_FT_STS[TopClaw].LastStep == h_FT_STS[TopClaw].Flag + 3) && (h_FT_STS[TopClaw].Step == h_FT_STS[TopClaw].Flag + 4)) {
                            // 第二个箱子放置完毕，解除锁紧
                            hDJI[0].DJI_Rotate_OK = 0;
                            hDJI[4].DJI_Rotate_OK = 0;
                            osDelay(500);

                            stack_for_up->set_OK = 1;
                        }
                    } else if ((stack_for_up->set_OK == 1) && (h_FT_STS[TopClaw].Step <= h_FT_STS[TopClaw].Flag + 3)) {
                        FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], shelf_down->z + 253.0, shelf_down->z + 10, h_FT_STS[BottomClaw].Flag + 4);
                        FT_Claw_Lift_Final(&h_FT_STS[TopClaw], shelf_up->z + 75.0, stack_for_up->z_High_Folded, h_FT_STS[TopClaw].Flag + 2);
                        if ((h_FT_STS[TopClaw].LastStep == h_FT_STS[TopClaw].Flag + 2) && (h_FT_STS[TopClaw].Step == h_FT_STS[TopClaw].Flag + 3)) {
                            Claw_Spider(Open);
                            osDelay(500);
                        }
                        FT_Claw_Lift_Final(&h_FT_STS[TopClaw], stack_for_up->z_High_Folded, stack_for_up->z_High + 200, h_FT_STS[TopClaw].Flag + 3); // 150待定
                        if ((h_FT_STS[TopClaw].LastStep == h_FT_STS[TopClaw].Flag + 3) && (h_FT_STS[TopClaw].Step == h_FT_STS[TopClaw].Flag + 4)&&(h_FT_STS[BottomClaw].Step == h_FT_STS[BottomClaw].Flag + 6)) {   //
                            // 第二个箱子放置完毕，解除锁紧
                            hDJI[0].DJI_Rotate_OK = 0;
                            hDJI[4].DJI_Rotate_OK = 0;
                            osDelay(500);

                            stack_for_up->set_OK = 1;
                        }
                    }
                    if (h_FT_STS[TopClaw].Step >= h_FT_STS[TopClaw].Flag + 3) {
                        FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], shelf_down->z + 10, shelf_down->z + 253.0, h_FT_STS[BottomClaw].Flag + 5); // 150待定
                    }
                }
            }

        } else if (argument == MI) {
            if ((hDJI[4].DJI_Rotate_Step >= hDJI[4].Flag + 4) && (hDJI[0].DJI_Rotate_Step >= hDJI[0].Flag + 3)) {
                // 抓取后回到原点，然后云台旋转
                Tripod_Angle_Servo_Final(&MI_Motor, ZERO, stack_for_down->angle, MI_Motor.Flag);
                if ((MI_Motor.MI_Rotate_LastStep == MI_Motor.Flag) && (MI_Motor.MI_Rotate_Step == MI_Motor.Flag + 1) && (clcs.Claw_lcs_state == 0)) // 旋转到跳变沿后，锁紧横移和前后
                {
                    hDJI[0].DJI_Rotate_OK = 1;
                    hDJI[4].DJI_Rotate_OK = 1;
                }
                if ((hDJI[4].DJI_Rotate_Step >= hDJI[4].Flag + 7) && (hDJI[0].DJI_Rotate_Step >= hDJI[0].Flag + 6)) {
                    Tripod_Angle_Servo_Final(&MI_Motor, stack_for_down->angle, stack_for_up->angle, MI_Motor.Flag + 1);
                    if ((MI_Motor.MI_Rotate_LastStep == MI_Motor.Flag + 1) && (MI_Motor.MI_Rotate_Step == MI_Motor.Flag + 2) && (cspider.Claw_spider_state == 2)) {
                        hDJI[0].DJI_Rotate_OK = 1;
                        hDJI[4].DJI_Rotate_OK = 1;
                    }
                    if ((hDJI[0].DJI_Rotate_Step >= hDJI[0].Flag + 9) && (hDJI[4].DJI_Rotate_Step >= hDJI[4].Flag + 10)) {
                        if (Step != 3) {
                            Tripod_Angle_Servo_Final(&MI_Motor, stack_for_up->angle, ZERO, MI_Motor.Flag + 2);
                        } else {
                            Tripod_Angle_Servo_Final(&MI_Motor, stack_for_up->angle, stack_for_up->angle, MI_Motor.Flag + 2);
                        }
                    }
                    if (MI_Motor.MI_Rotate_Step == MI_Motor.Flag + 3) {
                        action->Step++;
                        h_FT_STS[TopClaw].Flag    = h_FT_STS[TopClaw].Step;
                        h_FT_STS[BottomClaw].Flag = h_FT_STS[BottomClaw].Step;
                        MI_Motor.Flag             = MI_Motor.MI_Rotate_Step;
                        hDJI[0].Flag              = hDJI[0].DJI_Rotate_Step;
                        hDJI[4].Flag              = hDJI[4].DJI_Rotate_Step;
                    }
                }
            }
        }
    }
}

void Action_test_GoAndReturn(uint8_t argument)
{
    if (argument == CHASSIS) {
        if (h_FT_STS[BottomClaw].Step >= 2) {
            Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], 0, 1836 - 300, 1);
            Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], 1536, 1536, 2); // 在飞特舵机上升完成之前锁紧电机
            Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], 1536, 1836, 3);
            if ((h_FT_STS[BottomClaw].Step >= 3) && (h_FT_STS[TopClaw].Step >= 3)) {
                Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], 1836, 0, 4);
                Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], 0, 1836, 5);
                Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], 1836, 1836, 6);
                if ((h_FT_STS[BottomClaw].Step >= 5) && (h_FT_STS[TopClaw].Step >= 5)) {
                    Chassis_Position_Servo_test_Final(&hDJI[4], &hDJI[5], 1836, 0, 7);
                }
            }
        }
    } else if (argument == TRIPOD_DJI) {

    } else if (argument == FT_CLAW) {
        FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 0, stack[0].z_High_Folded, 1);
        FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 0, shelf[3].z + 10, 1);
        if ((h_FT_STS[BottomClaw].LastStep == 1) && (h_FT_STS[BottomClaw].Step == 2)) {
            Claw_Spider(Clip);
            hDJI[4].DJI_Rotate_OK = 1; // 锁紧
            osDelay(500);
        }

        if ((h_FT_STS[TopClaw].LastStep == 1) && (h_FT_STS[TopClaw].Step == 2)) {
            hDJI[4].DJI_Rotate_OK = 0; // 飞特舵机转完了，解除锁紧
        }

        if ((hDJI[4].DJI_Rotate_LastStep == 3) && (hDJI[4].DJI_Rotate_Step == 4)) {
            Claw_Spider(Clip); // 爪子夹取；
            Claw_LCS(CLOSE);
            osDelay(500);
        }

        if ((hDJI[4].DJI_Rotate_Step == 4) && (clcs.Claw_lcs_state == 0)) {
            FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 52, 152, 2);
        }

        if ((hDJI[4].DJI_Rotate_Step == 4) && (cspider.Claw_spider_state == 2)) {
            FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 340, 283, 2);
        }

        if (hDJI[4].DJI_Rotate_Step >= 6) {
            if ((h_FT_STS[BottomClaw].Step <= 4) && (h_FT_STS[TopClaw].Step <= 4)) {
                hDJI[4].DJI_Rotate_OK = 1;
            }
            FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 283, 340, 3);
            FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 152, 52, 3);
            if ((h_FT_STS[TopClaw].LastStep == 3) && (h_FT_STS[TopClaw].Step == 4)) {
                Claw_Spider(Open);
                osDelay(500);
            }
            if ((h_FT_STS[BottomClaw].LastStep == 3) && (h_FT_STS[BottomClaw].Step == 4)) {
                Claw_LCS(OPEN);
                osDelay(500);
            }
            if (clcs.Claw_lcs_state == 1) {
                FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 52, 152, 4);
            }
            if (cspider.Claw_spider_state == 1) {
                FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 340, 280, 4);
            }
            if ((h_FT_STS[BottomClaw].LastStep == 4) && (h_FT_STS[BottomClaw].Step == 5)) {
                hDJI[4].DJI_Rotate_OK = 0;
            }
            if ((h_FT_STS[TopClaw].LastStep == 4) && (h_FT_STS[TopClaw].Step == 5)) {
                hDJI[4].DJI_Rotate_OK = 0;
            }

            if ((hDJI[4].DJI_Rotate_LastStep == 7) && (hDJI[4].DJI_Rotate_Step == 8)) {
                Claw_Spider(Closure);
                Claw_LCS(OPEN);
                osDelay(300);
            }

            if ((hDJI[4].DJI_Rotate_Step == 8) && (clcs.Claw_lcs_state == 1) && (cspider.Claw_spider_state == 0)) {
                FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 152, 0, 5);
                FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 280, 0, 5);
            }
        }

    } else if (argument == MI) {
    }
}

void Action_test_2(uint8_t argument)
{

    if (argument == 0) {

    } else if (argument == 1) {

    } else if (argument == 2) {
        FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 0, 250, 1);
        FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 0, 250, 1);
        if (MI_Motor.MI_Rotate_Step >= 2) {
            FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 250, 280, 2);
            if (MI_Motor.MI_Rotate_Step >= 3) {
                FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 280, 250, 3);
                FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 250, 100, 2);
                FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 100, 250, 3);
                if (MI_Motor.MI_Rotate_Step >= 4) {
                    FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 250, 0, 4);
                    FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 250, 0, 4);
                }
            }
        }
    } else if (argument == 3) {
        if (h_FT_STS[BottomClaw].Step >= 2) {
            Tripod_Angle_Servo_Final(&MI_Motor, ZERO, QUARTER, 1);
            if (h_FT_STS[TopClaw].Step >= 3) {
                Tripod_Angle_Servo_Final(&MI_Motor, QUARTER, HALF, 2);
                if (h_FT_STS[BottomClaw].Step >= 4) {
                    Tripod_Angle_Servo_Final(&MI_Motor, HALF, ZERO, 3);
                }
            }
        }
    }
}

void Action_test_Claw(uint8_t argument)
{
    if (argument == CHASSIS) {

    } else if (argument == TRIPOD_DJI) {

    } else if (argument == FT_CLAW) {
        FT_Claw_Lift_Final(&h_FT_STS[TopClaw], 0, shelf[0].z, h_FT_STS[TopClaw].Flag);
        FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], 0, shelf[3].z, h_FT_STS[BottomClaw].Flag);
        // 底下的夹爪离开地面
        if ((h_FT_STS[BottomClaw].LastStep == h_FT_STS[BottomClaw].Flag) && (h_FT_STS[BottomClaw].Step == h_FT_STS[BottomClaw].Flag + 1) && (h_FT_STS[TopClaw].Step == h_FT_STS[TopClaw].Flag)) {
            Claw_Spider(Open); ///////////////////////////////////////////////////
            osDelay(500);
        }
        if ((h_FT_STS[TopClaw].LastStep == h_FT_STS[TopClaw].Flag) && (h_FT_STS[TopClaw].Step == h_FT_STS[TopClaw].Flag + 1)) { // Y方向走到了，开始夹取
            osDelay(10000);
            Claw_Spider(Clip); // 爪子夹取；
            Claw_LCS(CLOSE);
            osDelay(1000);
        }
        // 夹取后夹爪上升
        if ((h_FT_STS[TopClaw].Step >= h_FT_STS[TopClaw].Flag + 1) && (clcs.Claw_lcs_state == 0)) {
            FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], shelf[3].z, stack[0].z_Low, h_FT_STS[BottomClaw].Flag + 1);
            FT_Claw_Lift_Final(&h_FT_STS[TopClaw], shelf[0].z, shelf[0].z + 70, h_FT_STS[TopClaw].Flag + 1);
            if ((h_FT_STS[TopClaw].Step >= h_FT_STS[TopClaw].Flag + 2) && (h_FT_STS[BottomClaw].Step >= h_FT_STS[BottomClaw].Flag + 2)) {
                osDelay(10000);
                FT_Claw_Lift_Final(&h_FT_STS[BottomClaw], shelf[3].z + 170, shelf[3].z, h_FT_STS[BottomClaw].Flag + 2);
                FT_Claw_Lift_Final(&h_FT_STS[TopClaw], shelf[0].z + 70, shelf[0].z, h_FT_STS[TopClaw].Flag + 2);
                if ((h_FT_STS[TopClaw].Step >= h_FT_STS[TopClaw].Flag + 3) && (h_FT_STS[BottomClaw].Step >= h_FT_STS[BottomClaw].Flag + 3)) { // Y方向走到了，开始夹取
                    osDelay(1000);
                    Claw_Spider(Open); // 爪子放置；
                    Claw_LCS(OPEN);
                }
            }
        }

    } else if (argument == MI) {
    }
}

void Action_test_Module(uint8_t argument)
{
    if (argument == CHASSIS) {

    } else if (argument == TRIPOD_DJI) {

    } else if (argument == FT_CLAW) {

    } else if (argument == MI) {
    }
}
