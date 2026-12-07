/**
  *@note 此程序为欧艾迪绝对值编码器的接口程序；
		编码器大部分模式可通过CAN分析仪，用上位机进行设置；
		STM32仅通过CAN中断接收并处理角度数据；
		且编码器器的初始角度设为中值附近,但考虑到通用性，故把角度中值重映射到0°位置
  *@note 经测试，获取数据部分基本可行

  */
	
#include "OID_AbsEncoder.h"
#include "maths.h"
//定义欧艾迪绝对值编码器结构体
OID_AbsEncoder_Struct OID_AbsEncoder[OID_ENCODER_NUM];

/**
  * @brief 处理获取到的欧艾迪多圈编码器信息
  */
void OID_AbsEncoder_Process(can_rx_message_type* RxMsg)
{
	uint8_t i = 0;
	//根据标识符ID，将数据存入对应的结构体中(若编码器序号发生变化，则更改此处ID与i的对应关系
	switch(RxMsg->standard_id) 
	{
		case OID_ID1 : 
		case OID_ID2 : 
		case OID_ID3 : 
		{  
			i = RxMsg->standard_id - OID_ID1;break;
		}
		
		default : return;
	}
	
	OID_AbsEncoder[i].Last_Angle = OID_AbsEncoder[i].Now_Angle;  //更新上次获取角度值
	
	OID_AbsEncoder[i].ID = RxMsg->data[1];
	//根据数据手册解析角度值(实际上对于16圈12bit分辨率的编码器只有Byte3和Byte4有效)
	OID_AbsEncoder[i].Real_Angle = (float)((RxMsg->data[6]<<24)|(RxMsg->data[5]<<16)|(RxMsg->data[4]<<8)|(RxMsg->data[3]))*360/4096;
	//将实际角度值进行映射：具体方法为：将中值点映射到零点（则映射后的数据范围为-2880~2880°）
	OID_AbsEncoder[i].Now_Angle = OID_AbsEncoder[i].Real_Angle - 2880.0f; 
	//当当前值与上次值之差超过半量程之后，则报错（即圈数溢出）
	if(fabsf(OID_AbsEncoder[i].Now_Angle - OID_AbsEncoder[i].Last_Angle) >2880.0f) 
	{
		OID_AbsEncoder[i].OvErr_Flag = 1;  //置位圈数溢出标志位
		OID_AbsEncoder[i].Ready_Flag = 0;  //清除就绪标志位
	}
	else 
		OID_AbsEncoder[i].Ready_Flag = 1;  //置位就绪标志位
	
}



