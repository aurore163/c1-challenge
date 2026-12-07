#ifndef __DMPOWER_H
#define __DMPOWER_H
#include "main.h"
#define MOTOR1  0x01   //1电机ID
#define MOTOR2  0x02   //2电机ID
#define MOTOR3  0x03   //3电机ID
#define P_MIN   -12.5  //位置最小值
#define P_MAX   12.5   //位置最大值
#define V_MIN   -45    //速度最小值
#define V_MAX   45     //速度最大值
#define KP_MIN  0      //Kp最小值
#define KP_MAX  500    //Kp最大值
#define KD_MIN  0      //Kd最小值
#define KD_MAX  5      //Kd最大值
#define T_MIN   -18    //转矩最大值
#define T_MAX   18     //转矩最小值


//电机基础指令
#define ENable   0xFC  //使能电机
#define DISable  0xFD  //失能电机
#define POS_zero 0xFE  //保存位置零点
#define ERRor    0xFB	 //清除错误

#define DM_MITmode 		0x000  //失能电机
#define DM_PosSpdmode 0x100  //保存位置零点
#define DM_Speedmode  0x200	 //清除错误

//电机结构体
typedef struct
{
	//接收数据
  int p_int;
  int v_int;
  int t_int;
  float position;
  float velocity;
  float torque;
	
	//发送的数据
	float PS_targetPos;
	float PS_targetSpd;
	float PS_targetTor;
}Motor_t;

float uint_to_float(int x_int, float x_min, float x_max, int bits);
int 	float_to_uint(float x, float x_min, float x_max, int bits);

void DM_MIT_CtrlMotor(can_type* can_x,uint16_t ID, float _pos, float _vel,float _KP, float _KD, float _torq);
void DM_PosSpeed_CtrlMotor(can_type* can_x,uint16_t ID, float _pos, float _vel);
void DM_Speed_CtrlMotor(can_type* can_x,uint16_t ID, float _vel);
void DM_CtrlMotor(can_type* can_x,uint16_t ID, uint8_t data);
void DMPower_RX(can_rx_message_type *msg);
void DM_Motor_Control(void);
void DM_Motor_Init(void);
extern Motor_t MOTOR1_t,MOTOR2_t,MOTOR3_t;

#endif /* __DMPOWER__ */

