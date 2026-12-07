#include "main.h"

/**********************全局变量定义区************************************/

//电机状态等特性的定义
Chassis_MOTO MOTO[4]={0};
void VESC_Init(void)
{
	int i = 0;
	MOTO[0].id = VESC_MOTOR1;
	MOTO[1].id = VESC_MOTOR2;
	MOTO[2].id = VESC_MOTOR3;
	MOTO[3].id = VESC_MOTOR4;
	
	for(i = 0 ; i < 4 ; i++)
	{
		MOTO[i].first_state = 0;//一级状态（解锁或锁定）
		MOTO[i].setangle = 0;		//记录锁定时的角度
		MOTO[i].offset_check = 0;
		MOTO[i].offset_round = 0;
		MOTO[i].all_round = 0;
		MOTO[i].target_RPM  = 0;
	}
}
/**********************全局变量定义区************************************/

/**
  * @brief  接收电机数据
  * @param  id：ID号，记得减1
  * @retval 无
  */
void VESC_RX(can_rx_message_type *msg)//VESC接收处理函数
{
	uint8_t id = ((msg->extended_id) & 0xFF);   //ID减1，实际本杰明ID号：1-4；代码中电机数组的编号：0-3.
	int i = 0;
	
	//DMA_Printf(USART1,"id = %d\n", id);
	
	switch(id)
	{
		case VESC_MOTOR1: 
		case VESC_MOTOR2: 
		case VESC_MOTOR3: 
		case VESC_MOTOR4: 
		{
			i = id - VESC_MOTOR1;
			break;
		}
		default: return;
	}
	
	switch((msg->extended_id)>>8)
	{
		case CAN_PACKET_STATUS://速度处理与储存
					MOTO[i].RPM=msg->data[3]|(msg->data[2]<<8)|(msg->data[1]<<16)|(msg->data[0]<<24);
					break;
		
		case CAN_PACKET_STATUS_4://位置处理与储存
					MOTO[i].NowAngle=(((msg->data[6]<<8)|msg->data[7])/50.0f);
					if(MOTO[i].offset_check==0)
					{
						MOTO[i].all_round= 0;
						MOTO[i].offset_round= 0;
						MOTO[i].offset_check= 1;
						MOTO[i].LastAngle=MOTO[id].NowAngle;
						MOTO[i].offset_angle=MOTO[id].NowAngle;
					}
					if(MOTO[i].NowAngle-MOTO[i].LastAngle>=180.0f)
						MOTO[i].round_cnt--;
					if(MOTO[i].NowAngle-MOTO[i].LastAngle<-180.0f)
						MOTO[i].round_cnt++;
					
					MOTO[i].all_angle=(MOTO[i].round_cnt+(MOTO[i].NowAngle-MOTO[i].offset_angle));					
					MOTO[i].all_round=(MOTO[i].round_cnt+(MOTO[i].NowAngle-MOTO[i].offset_angle)/360.0f);
					
					MOTO[i].LastAngle=MOTO[i].NowAngle;
					break;
					
		default: return;
	}
}

void VESC_TX (can_type* can_x, Chassis_MOTO* MOTO, VESC_CAN_COMMAND_ID mode, int32_t data)
{
	
		int i=0;
		uint8_t transmit_mailbox;
		unsigned short can_id = 0;
    can_tx_message_type tx_message;
	
    tx_message.id_type = CAN_ID_EXTENDED; //拓展帧  CAN_ID_STD CAN_ID_EXT
    tx_message.frame_type = CAN_TFT_DATA; //数据帧
    tx_message.dlc = 0x08;          			//帧长度为8
		can_id = MOTO->id | mode<< 8;    //最终发送的id为 （被控制电机的ID | 被控制电机的模式）
		tx_message.standard_id = 0;
    tx_message.extended_id = can_id;      //控制拓展ID
	
		if(mode == CAN_PACKET_SET_RPM) //速度限幅
		{
			if(data > VESC_RPMRange) data = VESC_RPMRange;
			else if(data < -VESC_RPMRange) data = -VESC_RPMRange;
		}
		tx_message.data[0] = (uint8_t)((data>>24)	&0xff);
    tx_message.data[1] = (uint8_t)((data>>16)	&0xff);
    tx_message.data[2] = (uint8_t)((data>>8)	&0xff);
    tx_message.data[3] = (uint8_t)((data)			&0xff);
		
		transmit_mailbox = can_message_transmit(can_x, &tx_message);
		while((can_transmit_status_get(can_x, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL)&&(i<0xFFF))i++;
		//判断transmit_mailbox接收到的邮箱发送是否结束，发送结束则跳出循环，否则i持续累加，累加到设定值仍未发送结束，则超时，跳出循环
		
		//if(i >= 0XFF0) DMA_Printf(UART5,"CAN ERROR\n");
}



/**
  * @brief  VESC多圈位置环
  * @param  id；		电机ID号
	          speed:	执行位置环时的平均速度
						pos：		位置/圈，精度：4位数
						moto[]:	对应的VESC电机结构体，id号减1
						cnt:		速度环切位置环的位置点
  * @retval 无
**/
void vesc_pos(can_type* can_x, Chassis_MOTO* MOTO, int speed,float pos,float cnt)//vesc位置环  如：vesc_pos(CAN1 ,1000,2.0,MOTO[0]);    位置环发送数据为：(200*1000000)) 乘1000000为固定格式
{
	static float i;
	static float ab_angle;
	
	if(MOTO->first_state==0)//处于解锁态才运动
	{
		if(pos - MOTO->all_round > cnt || pos - MOTO->all_round < -cnt)		//状态1执行，不在同一圈里
		{
			if		 (pos >= MOTO->all_round)	VESC_TX(can_x, MOTO, CAN_PACKET_SET_RPM, speed);//speed原本没有负号
			else if(pos	< MOTO->all_round)	VESC_TX(can_x, MOTO, CAN_PACKET_SET_RPM,-speed);//speed原本有负号
		}
		else
		{
			i=pos;
			i=i-(int)i;
			ab_angle=i*360;
			MOTO->setangle=MOTO->offset_angle+ab_angle;
			if(MOTO->setangle>360) MOTO->setangle = MOTO->setangle-360;
			if(MOTO->setangle<0)   MOTO->setangle = 360-MOTO->setangle;
			
			VESC_TX(can_x,MOTO,CAN_PACKET_SET_POS,((1000000)*((int32_t)MOTO->setangle)));
			MOTO->first_state = 1;//状态更新为锁定态
		}
	}	
	else//处于锁定态
	{
		VESC_TX(can_x,MOTO,CAN_PACKET_SET_POS,((1000000)*((int32_t)MOTO->setangle)));//锁死电机
	}
}


void VESC_Control (void)
{
	VESC_TX(CAN2,&MOTO[0],CAN_PACKET_SET_RPM,MOTO[0].target_RPM);
	VESC_TX(CAN2,&MOTO[1],CAN_PACKET_SET_RPM,MOTO[1].target_RPM);
	VESC_TX(CAN2,&MOTO[2],CAN_PACKET_SET_RPM,MOTO[2].target_RPM);
	
}










