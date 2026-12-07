#ifndef __MECTEST_H
#define __MECTEST_H
#include "at32f403a_407.h"
#include "main.h"

#define Car_AutoMode  1			//自动模式
#define Car_HandMode  2			//手动模式
#define sensor_yes  	1			//抓取
#define sensor_no 		2			//放下
#define pitch_UP			1			//俯仰上升（局限于手动控制）
#define pitch_DOWN    2			//俯仰下降（局限于手动控制）
#define pitch_Stay    0			//俯仰保持（局限于手动控制）
#define RECE					1			//可以接球
#define NORECE				0			//不可以接球
#define IsSend				1			//可以发射
#define NoSend				0			//不可以发射
extern int flag_Mode;
extern int flag_sensor;
extern int flag_pitch;
extern int flag_receboll;
extern int flag_pat;
extern int time_count;
extern int flag_Send;

void FriWheelSpeed_set(int32_t num);
void pitch_set(HostPC_Data* car_data);
void shoot_set(HostPC_Data* car_data);


void MecReady(void);	//上电机构自检动作













#endif
