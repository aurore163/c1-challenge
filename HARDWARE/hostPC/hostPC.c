#include "hostPC.h"
#include "stdint.h"
#include "string.h"
#include "main.h"

HostPC_Data Car_Data;

Qt_Send_TypeDef Car_Send_Data;

/*********************************** 普通串口数数组接收  ********************************/
int is_data_correct(uint8_t* Rebuff)
{
	if((Rebuff[0]=='[') && (Rebuff[1]=='(') && (Rebuff[2]=='1') && (Rebuff[3]==')') && (Rebuff[17]==']'))
	{//此时数据包格式为:[(1)XX XX c XX XX XX XX] 一个数据XX俩个字节 一共18个字节
		Rebuff[18] = '0';
		return R1;
	}
	else if((Rebuff[0]=='[') && (Rebuff[1]=='(') && (Rebuff[2]=='2') && (Rebuff[3]==')') && (Rebuff[15]==']'))
	{//此时数据包格式为:[(2)XX XX c XX XX XX] 一个数据XX俩个字节 一共16个字节
		Rebuff[16] = '0';
		return R2;
	}
	else return 0 ;
}

void Qt_data(uint8_t* Rebuff)
{
	Car_Data.Car_Angle = 0;
	Car_Data.Car_Speed = 0;
	Car_Data.Car_Order = '0';
	Car_Data.Car_Target_MapX = 0;
	Car_Data.Car_Target_MapY = 0;
	Car_Data.Car_FriW1 = 0;
	Car_Data.Car_FriW2 = 0;
	Car_Data.Car_Spring = 0;
	switch(is_data_correct(Rebuff))
	{
		case R1:
		{
			Car_Data.Car_Angle = (int)(Rebuff[4] | Rebuff[5]<<8 );
			Car_Data.Car_Speed = (int)(Rebuff[6] | Rebuff[7]<<8 );
			Car_Data.Car_Order = (uint8_t)Rebuff[8];
			Car_Data.Car_Target_MapX = (int)(Rebuff[9]  | Rebuff[10]<<8 );
			Car_Data.Car_Target_MapY = (int)(Rebuff[11] | Rebuff[12]<<8 );
			Car_Data.Car_FriW1 = (int)(Rebuff[13] | Rebuff[14]<<8 );
			Car_Data.Car_FriW2 = (int)(Rebuff[15] | Rebuff[16]<<8 );
			if(Car_Data.Car_Angle == 65535) Car_Data.Car_Angle = -1;  //处理特殊情况:停止
			break;
		}
		case R2:
		{
			Car_Data.Car_Angle = (int)(Rebuff[4] | Rebuff[5]<<8);
			Car_Data.Car_Speed = (int)(Rebuff[6] | Rebuff[7]<<8);
			Car_Data.Car_Order = (uint8_t) Rebuff[8];
			Car_Data.Car_Target_MapX = (int)(Rebuff[9]  | Rebuff[10]<<8);
			Car_Data.Car_Target_MapY = (int)(Rebuff[11] | Rebuff[12]<<8);
			Car_Data.Car_Spring = (int)((int8_t)Rebuff[13] | (int8_t)Rebuff[14]<<8);  //处理特殊情况
			if(Car_Data.Car_Angle == 65535) Car_Data.Car_Angle = -1;  //处理特殊情况:停止
			break;
		}
		
		default:
		{
//			DMA_Printf(USART1,"数据错误\n");
			break;
		}
	}
}

void Handle_data(uint8_t* Rebuff)
{



	



}
/*********************************** 普通串口数数组接收  ***************************************/

	
	
/********************* 串口DMA循环链表接收模式 数组：usart_end  *************************/
int is_Data_correct(volatile uint8_t* Rebuff) //判断数据是否正确 和 区分R1 R2
{
	Rebuff -= 13;  //移到首地址，此时数据包格式为:[XX XX c XX XX XX XX] 一个数据数俩个字节 一共18个字节

	if((Rebuff[0]=='[') && (Rebuff[13]==']'))
	{
		return R1;
	}
	return 0;
}
// 返回值：1-数据正确（符合17字节帧格式），0-错误
// 返回值：1-14字节帧合法，0-非法
void Qt_Data(volatile uint8_t* Rebuff , HostPC_Data* car_data)
{
	
	  
		switch(is_Data_correct(Rebuff))
		{
			case R1:
			{
				Rebuff -= 13;
				car_data->Car_Angle = (int)(Rebuff[1] | Rebuff[2]<<8 );
				car_data->Car_Speed = (int)(Rebuff[3] | Rebuff[4]<<8 );
				car_data->Car_Order = (uint8_t)Rebuff[5];
				car_data->Car_FriW1 = (float)(Rebuff[5] | Rebuff[6]<<8 );
				car_data->Car_FriW2 = (float)(Rebuff[7] | Rebuff[8]<<8 );
				
				if(car_data->Car_Angle == 65535) car_data->Car_Angle = -1;  //处理特殊情况:停止
				break;
			}
			default:
			{
//				DMA_Printf(USART1,"数据错误\n");
				break;
			}
		}
//		DMA_Printf(USART1,"angle:%d   speed:%d   order:%c   mapX:%d",
//		Car_Data.Car_Angle, Car_Data.Car_Speed, Car_Data.Car_Order,  Car_Data.Car_Target_MapX
//		);
	
}
/********************* 串口DMA循环链表接收模式 数组：usart_end  *************************/


/******************************* Qt回传数据 ********************************************/
void Qt_Send_Data(usart_type* USARTx, Qt_Send_TypeDef* car_data)
{	
	DMA_Printf(USARTx,"[%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c]"
	,car_data->PosX.byte[0]			,car_data->PosX.byte[1]			,car_data->PosX.byte[2]			,car_data->PosX.byte[3]
	,car_data->PosY.byte[0]			,car_data->PosY.byte[1]			,car_data->PosY.byte[2]			,car_data->PosY.byte[3]
	,car_data->Yaw.byte[0]			,car_data->Yaw.byte[1]			,car_data->Yaw.byte[2]			,car_data->Yaw.byte[3]
	,car_data->Speed.byte[0]		,car_data->Speed.byte[1]		,car_data->Speed.byte[2]		,car_data->Speed.byte[3]
	,car_data->UpYaw.byte[0]		,car_data->UpYaw.byte[1]		,car_data->UpYaw.byte[2]		,car_data->UpYaw.byte[3]
	,car_data->UpHeight.byte[0]	,car_data->UpHeight.byte[1]	,car_data->UpHeight.byte[2]	,car_data->UpHeight.byte[3]
	,car_data->UpPitch.byte[0]	,car_data->UpPitch.byte[1]	,car_data->UpPitch.byte[2]	,car_data->UpPitch.byte[3]
	,car_data->Order);
}

void Qt_Send_Data_reset(Qt_Send_TypeDef* car_data)
{
	car_data->Order 								= 0;
	car_data->PosX.u32_PosX					= 0;
	car_data->PosY.u32_PosY					= 0;
  car_data->Yaw.u32_Yaw						= 0;
  car_data->Speed.u32_Speed				= 0;
  car_data->UpPitch.u32_UpPitch		= 0;
  car_data->UpHeight.u32_UpHeight	= 0;
  car_data->UpYaw.u32_UpYaw				= 0;
}
/******************************* Qt回传数据 ********************************************/














