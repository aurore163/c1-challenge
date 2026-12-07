#include "main.h"

extern int Pos_Cnt;
extern int Speed_Cnt;
extern pid_control moto[8];
pid_control *p;

void DJI_CanReceiveMsg(can_rx_message_type *msg)//判断电调返回的是CAN通信的数据
{
	int i;
	switch(msg->standard_id)//设置电调ID编号
	{
		case CAN_3508Moto1_ID:
		case CAN_3508Moto2_ID:
		case CAN_3508Moto3_ID:
		case CAN_3508Moto4_ID:
		case CAN_3508Moto5_ID:
		case CAN_3508Moto6_ID:
		case CAN_3508Moto7_ID:
		case CAN_3508Moto8_ID:
		{
			i = msg->standard_id - CAN_3508Moto1_ID;
			
			
			p=&moto[i];
			p->LastAngle = p->NowAngle;//转子机械角
			p->NowAngle = (int16_t)(msg->data[0]<<8 | msg->data[1]);   //当前转子机械角的角度
			//	p->NowAngle=p->NowAngle/8192*360;
			p->NowSpeed  = (int16_t)(msg->data[2]<<8 | msg->data[3]);   //当前速度值
			p->Now_current  = (int16_t)(msg->data[4]<<8 | msg->data[5]);//当前电流值
			p->temperature = (int8_t)(msg->data[6]);                   //当前温度值	

			if(p->M3508_Check==0)   //是否获取初始偏移角标志位
			{
				p->offset_angle=p->NowAngle;
				p->LastAngle =p->NowAngle;
				p->M3508_Check=1;
			}

			if(p->NowAngle - p->LastAngle > 4096)                      
				p->round_cnt--;                                        //圈数
			else if (p->NowAngle - p->LastAngle < -4096)
				p->round_cnt++;
				 
			p->all_angle  = (p->round_cnt * 8192 + p->NowAngle - p->offset_angle)*360/8192;
					
		}break;
		
		default:
			break;
	}

}

void set_moto_zero(pid_control *p)
{
	p->round_cnt = 0;
	p->all_angle = 0;
}

void set_moto_angle(pid_control *p,int Angle)
{
	
	p->round_cnt = (int)((Angle*8192/360 + p->offset_angle + p->NowAngle) / 8192 );  //计算总的圈数
	p->all_angle = Angle;
}

/**
 * @brief  大疆电机发送CAN数据帧
 * @param  can_x  选择的CAN
 * @param  ID     数据帧的ID
 * @param  id1   电机1电流给定
 * @param  id2   电机2电流给定
 * @param  id3   电机3电流给定
 * @param  id4   电机4电流给定
 */
//根据C620无刷电机电调使用说明配置
void DJI_CanSendMsg(can_type* can_x, int16_t  ID , int16_t id1 ,int16_t id2 , int16_t id3 , int16_t id4)
{
  u16 i=0;			//避免等待发送结束超时
	uint8_t transmit_mailbox;				//用于储存邮箱编号
  can_tx_message_type tx_message_struct;
	
  tx_message_struct.standard_id = ID;
  tx_message_struct.extended_id = 0;
  tx_message_struct.id_type = CAN_ID_STANDARD;
  tx_message_struct.frame_type = CAN_TFT_DATA;
  tx_message_struct.dlc = 0x08;					// 发送数据长度
  tx_message_struct.data[0] = id1 >> 8;	//取id1的高八位
  tx_message_struct.data[1] = id1;			//取id1的低八位
  tx_message_struct.data[2] = id2 >> 8;	//取id2的高八位
  tx_message_struct.data[3] = id2;			//取id2的低八位
  tx_message_struct.data[4] = id3 >> 8;	//取id3的高八位
  tx_message_struct.data[5] = id3;			//取id3的低八位
  tx_message_struct.data[6] = id4 >> 8;	//取id4的高八位
  tx_message_struct.data[7] = id4;			//取id4的低八位
	
  transmit_mailbox = can_message_transmit(can_x, &tx_message_struct);
  while((can_transmit_status_get(can_x, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL)&&(i<0xFFF))i++;
	//判断transmit_mailbox接收到的邮箱发送是否结束，发送结束则跳出循环，否则i持续累加，累加到设定值仍未发送结束，则超时，跳出循环
}
void M3508_Moto_Control()
{
//	
//	DJI_CanSendMsg(CAN1,0x200
//						,Speed_Pid(&moto[0],Car.Wheel_Speed[0])	//升降 //Position_Pid(&moto[4],moto[4].target_Angle)//
//						,Speed_Pid(&moto[1],Car.Wheel_Speed[1])	//升降 //Position_Pid(&moto[4],moto[4].target_Angle)//
//						,Speed_Pid(&moto[2],Car.Wheel_Speed[2])
//						,Speed_Pid(&moto[3],Car.Wheel_Speed[3]));
}
void M6020_Moto_Control()
{
   DJI_CanSendMsg(CAN1,0x1FF
						,Speed_Pid(&moto[0],Car.Wheel_Speed[0])	//升降 //Position_Pid(&moto[4],moto[4].target_Angle)//
						,Speed_Pid(&moto[1],Car.Wheel_Speed[1])	//升降 //Position_Pid(&moto[4],moto[4].target_Angle)//
						,Speed_Pid(&moto[2],Car.Wheel_Speed[2])
						,Speed_Pid(&moto[3],Car.Wheel_Speed[3]));
}

void Print_Moto_Data()
{
			printf("%d,%d,%d\n",moto[4].all_angle,moto[0].NowSpeed,moto[0].Now_current);
			printf("%d,%d,%d\n",moto[5].all_angle,moto[1].NowSpeed,moto[1].Now_current);
			printf("%d,%d,%d\n",moto[6].all_angle,moto[2].NowSpeed,moto[2].Now_current);
			printf("%d,%d,%d\n",moto[7].all_angle,moto[3].NowSpeed,moto[3].Now_current);
//		printf("%d\n",moto[4].NowAngle);
//	 	printf("%d\n",moto[5].NowAngle);
//		printf("%d\n",moto[7].NowAngle);
//			printf("%d,%d,%d\n",moto[4].NowAngle,moto[4].NowSpeed,moto[4].Now_current);
//			printf("%d,%d,%d\n",moto[5].NowAngle,moto[5].NowSpeed,moto[5].Now_current);
//			printf("%d,%d,%d\n",moto[6].all_angle,moto[6].NowSpeed,moto[6].Now_current);
//			printf("%d,%d,%d\n",moto[7].NowAngle,moto[7].NowSpeed,moto[7].Now_current);
}

