#include "main.h"
#include "DMPower.h"


Motor_t MOTOR1_t,MOTOR2_t,MOTOR3_t;

/**
 * @brief  uint转float
 * @param  x_int   最大值
 * @param  x_min   最小值
 * @param  bits    位数
 */
float uint_to_float(int x_int, float x_min, float x_max, int bits)
{
  float span = x_max - x_min;
  float offset = x_min;
  return ((float)x_int)*span/((float)((1<<bits)-1)) + offset;
}

/**
 * @brief  float转uint
 * @param  x_int   最大值
 * @param  x_min   最小值
 * @param  bits    位数
 */
int float_to_uint(float x, float x_min, float x_max, int bits)
{ 
  float span = x_max - x_min;
  float offset = x_min;
  return (int) ((x-offset)*((float)((1<<bits)-1))/span);
}

/**
 * @brief  MIT模式控下控制帧
 * @param  can_x  选择的CAN
 * @param  ID     数据帧的ID
 * @param  _pos   位置给定
 * @param  _vel   速度给定
 * @param  _KP    位置比例系数
 * @param  _KD    位置微分系数
 * @param  _torq  转矩给定值
 */
void DM_MIT_CtrlMotor(can_type* can_x, uint16_t ID, float _pos, float _vel,float _KP, float _KD, float _torq)
{
		u8 transmit_mailbox;//用于储存邮箱编号
		u16 i=0;//避免等待发送结束超时
	  can_tx_message_type TxMessage;
    uint16_t pos_tmp,vel_tmp,kp_tmp,kd_tmp,tor_tmp;
    
		TxMessage.standard_id = ID;
		TxMessage.extended_id = 0;
		TxMessage.id_type = CAN_ID_STANDARD;
		TxMessage.frame_type = CAN_TFT_DATA;
		TxMessage.dlc = 0x08;					// 发送数据长度

    pos_tmp = float_to_uint(_pos, P_MIN, P_MAX, 16);
    vel_tmp = float_to_uint(_vel, V_MIN, V_MAX, 12);
    kp_tmp = float_to_uint(_KP, KP_MIN, KP_MAX, 12);
    kd_tmp = float_to_uint(_KD, KD_MIN, KD_MAX, 12);
    tor_tmp = float_to_uint(_torq, T_MIN, T_MAX, 12);

    TxMessage.data[0] = (pos_tmp >> 8);
    TxMessage.data[1] = pos_tmp;
    TxMessage.data[2] = (vel_tmp >> 4);
    TxMessage.data[3] = ((vel_tmp&0xF)<<4)|(kp_tmp>>8);
    TxMessage.data[4] = kp_tmp;
    TxMessage.data[5] = (kd_tmp >> 4);
    TxMessage.data[6] = ((kd_tmp&0xF)<<4)|(tor_tmp>>8);
    TxMessage.data[7] = tor_tmp;
		
		transmit_mailbox = can_message_transmit(can_x, &TxMessage);
		while((can_transmit_status_get(can_x, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL)&&(i<0xFFF))i++;
		//判断transmit_mailbox接收到的邮箱发送是否结束，发送结束则跳出循环，否则i持续累加，累加到设定值仍未发送结束，则超时，跳出循环
}

/**
 * @brief  位置速度模式控下控制帧
 * @param  ID     数据帧的ID
 * @param  _pos   位置给定
 * @param  _vel   速度给定
 */
void DM_PosSpeed_CtrlMotor(can_type* can_x, uint16_t ID, float _pos, float _vel)
{
		u8 transmit_mailbox;//用于储存邮箱编号
		u16 i=0;//避免等待发送结束超时
	  can_tx_message_type TxMessage;
    uint8_t *pbuf,*vbuf;
    pbuf=(uint8_t*)&_pos;
    vbuf=(uint8_t*)&_vel;

		TxMessage.standard_id = ID; //位置速度模式ID加100
		TxMessage.extended_id = 0;
		TxMessage.id_type = CAN_ID_STANDARD;
		TxMessage.frame_type = CAN_TFT_DATA;
		TxMessage.dlc = 0x08;					// 发送数据长度

    TxMessage.data[0] = *pbuf;;
    TxMessage.data[1] = *(pbuf+1);
    TxMessage.data[2] = *(pbuf+2);
    TxMessage.data[3] = *(pbuf+3);
    TxMessage.data[4] = *vbuf;
    TxMessage.data[5] = *(vbuf+1);
    TxMessage.data[6] = *(vbuf+2);
    TxMessage.data[7] = *(vbuf+3);

		transmit_mailbox = can_message_transmit(can_x, &TxMessage);
		while((can_transmit_status_get(can_x, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL)&&(i<0xFFF))i++;
		//判断transmit_mailbox接收到的邮箱发送是否结束，发送结束则跳出循环，否则i持续累加，累加到设定值仍未发送结束，则超时，跳出循环
}


/**
 * @brief  速度模式控下控制帧
 * @param  hcan   CAN的句柄
 * @param  ID     数据帧的ID
 * @param  _vel   速度给定
 */
void DM_Speed_CtrlMotor(can_type* can_x, uint16_t ID, float _vel)
{
     u8 transmit_mailbox;//用于储存邮箱编号
		u16 i=0;//避免等待发送结束超时
	  can_tx_message_type TxMessage;
	
    uint8_t *vbuf;
    vbuf=(uint8_t*)&_vel;

		TxMessage.standard_id = ID;
		TxMessage.extended_id = 0;
		TxMessage.id_type = CAN_ID_STANDARD;
		TxMessage.frame_type = CAN_TFT_DATA;
		TxMessage.dlc = 0x04;					// 发送数据长度

    TxMessage.data[0] = *vbuf;
    TxMessage.data[1] = *(vbuf+1);
    TxMessage.data[2] = *(vbuf+2);
    TxMessage.data[3] = *(vbuf+3);
		
		transmit_mailbox = can_message_transmit(can_x, &TxMessage);
		while((can_transmit_status_get(can_x, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL)&&(i<0xFFF))i++;
		//判断transmit_mailbox接收到的邮箱发送是否结束，发送结束则跳出循环，否则i持续累加，累加到设定值仍未发送结束，则超时，跳出循环
}

/**
 * @brief  电机命令
 * @param  hcan   CAN的句柄
 * @param  ID     数据帧的ID      
 * @param  data   命令帧
 */
void DM_CtrlMotor(can_type* can_x, uint16_t ID, uint8_t data)
{
		u8 transmit_mailbox;//用于储存邮箱编号
		u16 i=0;//避免等待发送结束超时
	  can_tx_message_type TxMessage;
    
		TxMessage.standard_id = ID;
		TxMessage.extended_id = 0;
		TxMessage.id_type = CAN_ID_STANDARD;
		TxMessage.frame_type = CAN_TFT_DATA;
		TxMessage.dlc = 0x08;					// 发送数据长度
    TxMessage.data[0] = (uint8_t)0xFF;
    TxMessage.data[1] = (uint8_t)0xFF;
    TxMessage.data[2] = (uint8_t)0xFF;
    TxMessage.data[3] = (uint8_t)0xFF;
    TxMessage.data[4] = (uint8_t)0xFF;
    TxMessage.data[5] = (uint8_t)0xFF;
    TxMessage.data[6] = (uint8_t)0xFF;
    TxMessage.data[7] = (uint8_t)data;

		transmit_mailbox = can_message_transmit(can_x, &TxMessage);
		while((can_transmit_status_get(can_x, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL)&&(i<0xFFF))i++;
		//判断transmit_mailbox接收到的邮箱发送是否结束，发送结束则跳出循环，否则i持续累加，累加到设定值仍未发送结束，则超时，跳出循环
}


void DMPower_RX(can_rx_message_type *msg)
{ 

	switch(msg->standard_id)
	{
		case MOTOR1:
			{   //接收MOTOR1数据 将浮点数转换为整型后按比例转换为浮点数
				//DMA_Printf(UART5,"%d,%d\r\n",msg->data[1],msg->data[2]);
				MOTOR1_t.p_int=((uint16_t)(msg->data[1]<<8)|msg->data[2]);
				MOTOR1_t.v_int=((msg->data[3]<<4)|(msg->data[4]>>4));
				MOTOR1_t.t_int=(((msg->data[4]&0xF)<<8)|msg->data[5]);
				MOTOR1_t.position = uint_to_float(MOTOR1_t.p_int, P_MIN, P_MAX, 16); //位置
				MOTOR1_t.velocity = uint_to_float(MOTOR1_t.v_int, V_MIN, V_MAX, 12); //速度
				MOTOR1_t.torque = uint_to_float(MOTOR1_t.t_int, T_MIN, T_MAX, 12); 	 //扭矩
				break;
			}
			case MOTOR2:
			{  //接收MOTOR2数据
				MOTOR2_t.p_int=((uint16_t)(msg->data[1]<<8)|msg->data[2]);
				MOTOR2_t.v_int=(msg->data[3]<<4)|(msg->data[4]>>4);
				MOTOR2_t.t_int=((msg->data[4]&0xF)<<8)|msg->data[5];
				MOTOR2_t.position = uint_to_float(MOTOR2_t.p_int, P_MIN, P_MAX, 16); 
				MOTOR2_t.velocity = uint_to_float(MOTOR2_t.v_int, V_MIN, V_MAX, 12); 
				MOTOR2_t.torque = uint_to_float(MOTOR2_t.t_int, T_MIN, T_MAX, 12);
				break;
			}
			case MOTOR3:
			{   //接收MOTOR3数据
				MOTOR3_t.p_int=((uint16_t)(msg->data[1]<<8)|msg->data[2]);
				MOTOR3_t.v_int=(msg->data[3]<<4)|(msg->data[4]>>4);
				MOTOR3_t.t_int=((msg->data[4]&0xF)<<8)|msg->data[5];
				MOTOR3_t.position = uint_to_float(MOTOR3_t.p_int, P_MIN, P_MAX, 16); 
				MOTOR3_t.velocity = uint_to_float(MOTOR3_t.v_int, V_MIN, V_MAX, 12); 
				MOTOR3_t.torque = uint_to_float(MOTOR3_t.position, T_MIN, T_MAX, 12); 
				break;
			}
			
			default:
				break;
	}
}

void DM_Motor_Init(void)
{
	
	MOTOR1_t.PS_targetSpd = 2.0;
	MOTOR2_t.PS_targetSpd = 3.0;
	MOTOR2_t.PS_targetPos = DM_SendReady;
	DM_CtrlMotor(CAN1, MOTOR1+DM_PosSpdmode ,ENable);
	DM_CtrlMotor(CAN1, MOTOR2+DM_PosSpdmode ,ENable);
}

void DM_Motor_Control(void)
{
	DM_PosSpeed_CtrlMotor(CAN1, MOTOR1+DM_PosSpdmode ,MOTOR1_t.PS_targetPos, MOTOR1_t.PS_targetSpd);
	
	DM_PosSpeed_CtrlMotor(CAN1, MOTOR2+DM_PosSpdmode ,MOTOR2_t.PS_targetPos, MOTOR2_t.PS_targetSpd);
}
