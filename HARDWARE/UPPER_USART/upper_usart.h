#ifndef UPPER_USART_H
#define UPPER_USART_H

#include "at32f403a_407.h"
#include "AGV.h"

#define Qt      1		//1为使能Qt   ，0为不使能
#define Handle  1		//1为使能摇杆 ，0为不使能
#define visualRadar  1
#define R1  		1
#define R2  		2

typedef union  {
    float value;
    uint8_t byte[4];
}unionFloat;
typedef union  {
    uint16_t value;
    uint8_t byte[2];
}unionUint16_t;
typedef union  {
    short value;
    uint8_t byte[2];
}unionShort;


typedef struct
{
/******************一二代qt*********************************/
    int Car_Angle;
    int Car_Speed;
    char Car_Order;
    int Car_Target_MapX;
    int Car_Target_MapY;
    int Car_FriW1;
    int Car_FriW2;
    int Car_Spring;
/******************一二代qt*********************************/
/******************三代qt*********************************/
    unionShort     Qt_Angle;
    unionUint16_t  Qt_Speed;
    unionUint16_t  Qt_FriW1;
    unionUint16_t  Qt_FriW2;
    unionUint16_t  now_FriW1;
    unionUint16_t  now_FriW2;
    uint8_t        Qt_Order;
    uint8_t        Qt_Eff_Order;
    uint8_t        move;
    uint8_t        move2;
    unionFloat     Car_x;
    unionFloat     Car_y;
    unionFloat     Car_yaw;
    unionFloat     Car_dis;
    // int Car_Angle;
    // int Car_Speed;
    // uint8_t Car_Order;
    uint8_t Car_Eff_Order;
    // int Car_FriW1;
    // int Car_FriW2;
/******************三代qt*********************************/

}HostPC_Data;


typedef struct
{
    float   car_angle;
    float   car_last_angle;
    float   car_d_angle;
    float   car_speed;
    float   car_last_speed;
    int     car_flag;          //标志位：停止 0  运动 1
    int     car_turn;          //标志位：直线 0  转向 1
    int     car_circlr;        //标志位：左转 1  右转 2
    float   car_target_x;      //目标坐标x
    float   car_target_y;      //目标坐标y
    int     car_point;         //目标点位
    float 	UpPitch;
    float	UpHeight;
    float	UpYaw;
    int     stop_flag;         //彻底停止标志位
    int     car_lock;          //锁住标志位
    int8_t  last_order;        //上一个命令标志位
    uint8_t turn_protect;      //边走边转松手保护
    uint8_t angle_protect;     //变换方向保护
    uint8_t aim_basket;        //对准篮筐
    uint8_t laser_protect;     //雷达偏移保护
    uint8_t Straight_last_flag; //上一个运动直线行走标志位
    uint8_t reset_flag;         //舵轮复位
    uint8_t yun_basket;         //运球标准位
    int     time;               //计时器
    int     last_time;
    uint8_t up_flag;            //抬升标志位
    uint8_t move;               //锁偏航
    float   afa;

}Car_order;

// typedef struct
// {
//
//
//
//
// }down_data;
extern Chassis_speed carrun;
extern Car_order car_order;
extern HostPC_Data Car_Data;
extern uint8_t flag;
extern S_curve_date S_angle;

void Qt_Data(uint8_t* Rebuff , HostPC_Data* car_data);
int is_Data_correct(uint8_t* Rebuff); //判断数据是否正确 和 区分R1 R2
void R1Data(uint8_t* rebuf);
void R2Data(uint8_t* rebuf);
void Data_handle (void);
void data_get(volatile uint8_t* Rebuff);
void data_up(void);
void Qt_data_up(void);
int Data3_correct(volatile uint8_t* Rebuff);
void Qt3_Data(volatile uint8_t* Rebuff , HostPC_Data* car_data);
void upper_data_up(void);
#endif //UPPER_USART_H
