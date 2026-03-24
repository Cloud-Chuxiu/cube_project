#ifndef ACTION_H
#define ACTION_H

#include "Thread_Start.h"

#define BOTTOM_BOX 80
#define UPPER_BOX 380


typedef enum
{
    CHASSIS = 0, //底盘线程
    TRIPOD_DJI = 1, //云台横移线程
    FT_CLAW = 2, //升降抓取线程
    MI = 3, //云台旋转小米电机线程
}
argument_flag;//云台角度



typedef struct 
{
    uint8_t ID;
    uint8_t box_ID;
    int16_t x;
    int16_t y;
    int16_t z_Low;
    int16_t z_Low_Folded;
    int16_t z_High;
    int16_t z_High_Folded;
    int8_t  angle;
    int8_t  set_OK;           //标识是否放置好
    uint8_t Pairing_OK;
}stack_data;


typedef struct 
{
    uint8_t Step;
    uint8_t ID;
}Action_data;

typedef struct 
{
    uint8_t ID;
    uint8_t box_ID;
    int16_t x;
    int16_t y;
    int16_t z;
    uint8_t Pairing_OK;
    stack_data stack_to_pair;
}shelf_data;

extern shelf_data shelf[6];
extern stack_data stack[6];
extern Action_data action[4];
extern shelf_data real_shelf[6];
extern stack_data real_stack[6];



void FirstAction();
void FirstAction_test();

void Action_test(uint8_t argument);

void Action_test_2(uint8_t argument);
void Action_test_Claw(uint8_t argument);

void Action_test_Module(uint8_t argument);
void Action_test_GoAndReturn(uint8_t argument);

void Action_Move(shelf_data *shelf_up, shelf_data *shelf_down, stack_data *stack_for_up, stack_data *stack_for_down, Action_data *action, uint8_t argument,uint8_t Step);



#endif // !ACTION_H

