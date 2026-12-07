//#include "motor_drive.h"
//#include "pid.h"

//extern int Pos_Cnt1, Pos_Cnt2, Pos_Cnt3, Pos_Cnt4;

//extern int Speed_Cnt;


//extern  Chassis_MOTO MOTO[8];
//KalmanFilter kf[8];
//KalmanFilter kfc;

//extern unsigned char a;
//wheet_positioning wheel_pos[2];//舵轮定位结构体
//float MOTO_zero_angle[4]={132.979518,256.0,72.686547,348.047877};// ;196.084987
///*****************************************************************************/
//                 车的1号舵->3  2->4  3->2  4->1
///*****************************************************************************/




///**
//  * @brief  CAN数据接收处理函数
//  * @param  msg：CAN接收到的数据包
//  * @retval 无
//  * @note  	无
//  */
//void CanReceiveMsgProcess(can_rx_message_type *msg)//判断电调
//{
//	int i;
//	switch(msg->standard_id)
//	{
//		case CAN_GM6020_Moto3_ID:
//		{
//			i=0;

//		}break;
//		case CAN_GM6020_Moto4_ID:
//		{
//			i=1;

//		}break;
//		case CAN_GM6020_Moto1_ID:
//		{
//			i=2;

//		}break;
//		case CAN_GM6020_Moto2_ID:
//		{
//			i=3;

//		}break;
//		case	CAN_DJI_Moto3_ID:			//DJI_M3508M2006_ID1_4://
//		{
//			i=4;

//		}break;
//		case CAN_DJI_Moto4_ID:
//		{
//			i=5;

//		}break;
//		case CAN_DJI_Moto1_ID:
//		{
//			i=6;

//		}break;
//		case CAN_DJI_Moto2_ID:
//		{
//			i=7;

//		}break;

//	}
//	//根据电调ID编号（1-8）设置相应的电机数组编号（0-7）
//	//取出ID最后一位数字然后减一得到数组序号
//	i=(msg->StdId&0x0F)-1;//例如CAN_DJI_Moto8_ID=0x208,与上0x0F之后，值为8，取出了最后一位即ID，再减一得到数组中的i值=7


//	//先赋值LastAngle=NowAngle，后面就不会在静止的时候出现圈数减一圈

//	MOTO[i].pid_control.LastAngle =MOTO[i].pid_control.NowAngle;

//	//当前转子机械角的角度，0-8191
//	MOTO[i].pid_control.NowAngle = (uint16_t)(msg->data[0]<<8 | msg->data[1]);

//		if(i==3) DMA_Printf(USART1,"%d\r\n",p->NowAngle);

//	//是否获取初始偏移角标志位
//	if(MOTO[i].pid_control.M3508_Check==0&&(i>=0&&i<=3))
//	{
//		MOTO[i].pid_control.offset_angle=MOTO[i].pid_control.NowAngle;
//		MOTO[i].pid_control.LastAngle =MOTO[i].pid_control.NowAngle;
//		MOTO[i].M3508_Check=1;
//	}


//	if(i<4)
//	{
//		//当前角度（转换成了度数）0-360,单单对6020而言的，3508不要用这个，reset_angle为复位时6020的角度，直接转换为0度
//		if((((float)(MOTO[i].pid_control.NowAngle))/8192*360)>=MOTO_zero_angle[i]&&(((float)(MOTO[i].pid_control.NowAngle))/8192*360)<360)
//			MOTO[i].pid_control.WheelAngle=(int)(360-((((float)(MOTO[i].pid_control.NowAngle))/8192*360)-MOTO_zero_angle[i]));

//		else if((((float)(MOTO[i].pid_control.NowAngle))/8192*360)>0&&(((float)(MOTO[i].pid_control.NowAngle))/8192*360)<MOTO_zero_angle[i])
//		MOTO[i].pid_control.WheelAngle=(int)(360-(((float)(MOTO[i].pid_control.NowAngle))/8192*360+(360-MOTO_zero_angle[i])));
//	//	p->WheelAngle=((float)(p->NowAngle))/8192*360;
//		//当前速度
//	}
//	//计算当前速度
//	if(i<4)//舵向轮子
//	MOTO[i].pid_control.NowSpeed  = -(int16_t)(msg->data[2]<<8 | msg->data[3]);//因为舵轮的6020是倒着装的，所以速度要取负号反过来
//	else if(i>=4)//动力轮子
//	MOTO[i].pid_control.NowSpeed  = (int16_t)(msg->data[2]<<8 | msg->data[3]);

//	//当前电流
//	MOTO[i].pid_control.Now_current  = (int16_t)(msg->data[4]<<8 | msg->data[5]);


//	//电机屁股的圈数
//	if(MOTO[i].pid_control.NowAngle - MOTO[i].pid_control.LastAngle > 4096)                      //get_total_angle/*
//		MOTO[i].pid_control.round_cnt--;
//	else if (MOTO[i].pid_control.NowAngle - MOTO[i].pid_control.LastAngle < -4096)
//		MOTO[i].pid_control.round_cnt ++;

//	MOTO[i].pid_control.last_all_angle=MOTO[i].pid_control.all_angle;
//	//总度数，屁股一圈360，减速比19：1，电机轴一圈：360*36=12960,是累计圈数
//	if(i<4)//舵向轮子
//	MOTO[i].pid_control.all_angle  = (float)(MOTO[i].pid_control.round_cnt * 8192 + MOTO[i].pid_control.NowAngle - MOTO[i].pid_control.offset_angle)/8192*360;
//	else if(i>=4)//动力轮子
//	MOTO[i].pid_control.all_angle  = (float)(MOTO[i].pid_control.round_cnt * 8192 + MOTO[i].pid_control.NowAngle - MOTO[i].pid_control.offset_angle)/(8192*19)*360;

//	// for(int j=4;j<8;j++)
//	// {
//	// 	MOTO[j].pid_control.NowSpeed=kalman_update(&kf[j], MOTO[j].pid_control.NowSpeed);
//	// }

//}


///**
//  * @brief  电机参数初始化
//	* @param  reset：复位提示标志，1：舵轮复位初始化，0：普通初始化
//  * @note
//  * @retval 无
//**/
//void MOTO_Init(_Bool reset)
//{
//	int i=0;
//	int t=0;


//	/*********舵向电机与驱动电机的减速比（过了减速箱和齿轮比后得出的最终减速比）******************/
//	MOTO[0].moderating_ratio=142.8;
//	MOTO[1].moderating_ratio=142.8;
//	MOTO[2].moderating_ratio=142.8;
//	MOTO[3].moderating_ratio=142.8;

//	MOTO[4].moderating_ratio=19;
//	MOTO[5].moderating_ratio=19;
//	MOTO[6].moderating_ratio=19;
//	MOTO[7].moderating_ratio=19;


//	/***************************参数初始化*************************************/

//	for(i=0;i<8;i++)
//	{
//		MOTO[i].Last_speed=MOTO[i].NowSpeed=0;
//		MOTO[i].LastAngle=MOTO[i].NowAngle=0;
//		MOTO[i].pid_control.P_LastError=MOTO[i].pid_control.P_LlastError=MOTO[i].pid_control.P_NowError=MOTO[i].offset_angle=0;
//		MOTO[i].pid_control.S_LastError=MOTO[i].pid_control.S_LlastError=MOTO[i].pid_control.S_NowError=MOTO[i].offset_angle=0;

//		MOTO[i].M3508_Check=0;
//		MOTO[i].round_cnt=0;
//		MOTO[i].pid_control.P_OutputValue=MOTO[i].pid_control.S_OutputValue=0;

//		MOTO[i].all_angle=0;
//		MOTO[i].reset_angle=0;
//		if(reset==1)
//		{
//			for(t=0;t<4;t++)
//				MOTO[i].reset_angle=90;
//			//			MOTO[i].last_all_angle=90;//每次复位完，四个轮子处于俯视图的竖直状态，第一次进行优劣弧计算的时候，总计角度应该为90°
//			//			MOTO[i].all_angle=90;


//		}
//	}
//}


// void vescmotor_init()
// {
// 	vesc_pos(0,3000,2000.0,MOTO[0],0.5);
// 	vesc_pos(1,3000,2000.0,MOTO[1],0.5);
// 	vesc_pos(2,3000,2000.0,MOTO[2],0.5);
// 	vesc_pos(3,3000,2000.0,MOTO[3],0.5);

// }














