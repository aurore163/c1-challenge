#ifndef __DJI_MOTOR_H
#define __DJI_MOTOR_H
#include "at32f403a_407.h"
#include "can.h"
#include "pid.h"

//…Ë÷√µÁµ˜ID±‡∫≈
#define	CAN_3508Moto1_ID  0x201
#define	CAN_3508Moto2_ID  0x202
#define	CAN_3508Moto3_ID  0x203
#define	CAN_3508Moto4_ID  0x204
#define	CAN_3508Moto5_ID  0x205
#define	CAN_3508Moto6_ID  0x206
#define	CAN_3508Moto7_ID  0x207
#define	CAN_3508Moto8_ID  0x208

#define Reduction_ratio 19


void DJI_CanReceiveMsg(can_rx_message_type * msg);
void DJI_CanSendMsg(can_type* can_x,int16_t  ID , int16_t id1 ,int16_t id2 , int16_t id3 , int16_t id4);

void M3508_Moto_Control(void);
void set_moto_zero(pid_control *p);
void set_moto_angle(pid_control *p,int Angle);
void M6020_Moto_Control(void);
void Print_Moto_Data(void);
#endif

