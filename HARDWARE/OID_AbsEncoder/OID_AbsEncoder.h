#ifndef OID_ABSENCODER_H
#define OID_ABSENCODER_H

#include "main.h"

//用到的OID多圈绝对值编码器的数量，此值会决定编码器结构体的深度
#define OID_ENCODER_NUM 3

//OID编码器的地址及标识符ID
#define OID_ID1		0X81
#define OID_ID2		0X82
#define OID_ID3		0X83

/**
  *判断CAN报文ID是否符合预定义的编码器ID;
  *用于CAN接收中断服务函数中根据ID选择对应的数据处理函数
  */
#define IS_OID_ID(RxMessage) 	((RxMessage.StdId == OID_ID1) || (RxMessage.StdId == OID_ID2) || (RxMessage.StdId == OID_ID3))

/**
  *判断编码器是否全部就绪;
  *可根据实际编码器数量进行修改
  */
#define IS_OID_READY	((OID_AbsEncoder[0].Ready_Flag == 1))

//欧艾迪多圈绝对值编码器的信息结构体
typedef struct
{
	float Last_Angle;   //上次获取到的角度值
	float Now_Angle;    //这次获取到的角度值
	float Real_Angle;   //读取到的真实角度值
	uint8_t OvErr_Flag; //圈数溢出报错
	uint8_t Ready_Flag; //编码器就绪标志,避免还未读取到编码器数据时就进行PID运算
	uint8_t ID;
} OID_AbsEncoder_Struct; 

extern OID_AbsEncoder_Struct OID_AbsEncoder[OID_ENCODER_NUM];

void OID_AbsEncoder_Process(can_rx_message_type* RxMsg);
#endif
