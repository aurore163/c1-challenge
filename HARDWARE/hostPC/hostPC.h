#ifndef __HOSTPC_H
#define __HOSTPC_H

#include "at32f403a_407.h"

/*************************************** 收包 *****************************************/
#define Qt      1		//1为使能Qt   ，0为不使能
#define Handle  1		//1为使能摇杆 ，0为不使能
#define visualRadar  1
#define R1  		1
#define R2  		2
typedef struct 
{
	int Car_Angle;
	int Car_Speed;
	uint8_t Car_Order;
	int Car_Target_MapX;
	int Car_Target_MapY;
	float Car_FriW1;
	float Car_FriW2;
	int Car_Spring;
	int Car_R2FriW;
}HostPC_Data;

extern HostPC_Data Car_Data;

//直接用数组接收，并检查数据格式正确，但是会导致重复开关DMA接收导致程序崩溃卡死 (不建议使用)
void Qt_data(uint8_t* Rebuff);        
void Handle_data(uint8_t* Rebuff);
int is_data_correct(uint8_t* Rebuff); //判断数据是否正确 和 区分R1 R2


void Qt_Data(volatile uint8_t* Rebuff , HostPC_Data* car_data);
int is_Data_correct(volatile uint8_t* Rebuff); //判断数据是否正确 和 区分R1 R2
/*************************************** 收包 *****************************************/



/*************************************** 发包 *****************************************/
/****************** 发送数据包共用体处理 ***************************/
typedef union  {
    float u32_PosX;
    uint8_t byte[4];
}MyDataPosX;
typedef union  {
    float u32_PosY;
    uint8_t byte[4];
}MyDataPosY;
typedef union  {
    float u32_Yaw;
    uint8_t byte[4];
}MyDataYaw;
typedef union  {
    float u32_Speed;
    uint8_t byte[4];
}MyDataSpeed;
typedef union  {
    float u32_UpPitch;
    uint8_t byte[4];
}MyDataUpPitch;
typedef union  {
    float u32_UpHeight;
    uint8_t byte[4];
}MyDataUpHeight;
typedef union  {
    float u32_UpYaw;
    uint8_t byte[4];
}MyDataUpYaw;
typedef struct
{
    MyDataPosX 			PosX;
    MyDataPosY 			PosY;
    MyDataYaw 			Yaw;
    MyDataSpeed 		Speed;
    MyDataUpPitch 	UpPitch;
    MyDataUpHeight 	UpHeight;
    MyDataUpYaw 		UpYaw;
    char 						Order;
} Qt_Send_TypeDef;

extern Qt_Send_TypeDef Car_Send_Data;
/****************** 发送数据包共用体处理 ***************************/
void Qt_Send_Data(usart_type* USARTx, Qt_Send_TypeDef* car_data);
void Qt_Send_Data_reset(Qt_Send_TypeDef* car_data);

/*************************************** 发包 *****************************************/
#endif
