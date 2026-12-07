#ifndef __MOTOR_DRIVE_H
#define __MOTOR_DRIVE_H

// #include "AGV.h"
#include "can.h"


//设置电调ID编号M3508/M2006/GM6020
#define	CAN_DJI_Moto1_ID  0x200+1       //0x201
#define	CAN_DJI_Moto2_ID  0x200+2      //0x202
#define	CAN_DJI_Moto3_ID  0x200+3      //0x203
#define	CAN_DJI_Moto4_ID  0x200+4      //0x204
#define CAN_DJI_Moto5_ID  0x205
#define CAN_DJI_Moto6_ID  0x206
#define CAN_DJI_Moto7_ID  0x207
#define CAN_DJI_Moto8_ID  0x208


#define MOTO_Rate 19

#define CAN_GM6020_Moto1_ID 0x204+1     //0x204+1
#define CAN_GM6020_Moto2_ID 0x204+2     //0x204+2
#define CAN_GM6020_Moto3_ID 0x204+3     //0x204+3
#define CAN_GM6020_Moto4_ID 0x204+4    //0x204+4
//2006的ID拨码：1234号，开关打上为1
//1000：ID=1
//0100：ID=2
//1100：ID=3
//0010：ID=4

#define DJI_M3508M2006_ID1_4 0x200   //m3508和m2006的前4个ID的标识符

#define DJI_M3508M2006_ID5_8 0x1FF   //m3508和m2006的后4个ID的标识符


#define DJI_GM6020_ID1_4 0x1FF   //gm6020的前4个ID的标识符
#define DJI_GM6020_ID5_7 0x2FF   //gm6020的后3个ID的标识符,这个没有ID8

#define AGV_R  85  //m3508和m2006的前4个ID的标识符(mm)，舵轮3508包胶轮的半径为85，周长：534.070751


//#define R  85  //m3508和m2006的前4个ID的标识符(mm)，舵轮3508包胶轮的半径为85，周长：534.070751

//舵轮定位结构体
typedef struct
{
    float d_wheel_distance;
    float all_distance;
    float d_x;
    float d_y;
    float robo_pos_x;
    float robo_pos_y;
    // float d_pos[4];
    // float last_d_pos[4];
    // float add_angle;//角度的累计值
    // int locate_id;
    // int angle_id;
}wheet_positioning;


// 卡尔曼滤波器结构体
typedef struct {
    float x;    // 状态估计值 (速度)
    float P;    // 误差协方差
    float Q;    // 过程噪声方差
    float R;    // 测量噪声方差
} KalmanFilter;




extern wheet_positioning wheel_pos[2];


void MOTO_Init(_Bool reset);
void CanReceiveMsgProcess(can_rx_message_type * msg);//判断电调
void vescmotor_init();
void Moto_Control(uint8_t move);
void MOTOR_STOP(void);
void Moto_arrive_stop(void);
// KalmanFilter kalman_init(float initial_speed, float process_noise, float measurement_noise);
void kalman_init(KalmanFilter* kf_,float initial_speed, float process_noise, float measurement_noise);
float kalman_update(KalmanFilter* kf, float measurement);

#endif





