#include "MecTest.h"
#include "main.h"

/*********** 标志位 *****************/
int flag_Mode  = Car_HandMode;
int flag_sensor = sensor_no;
int flag_pitch = pitch_Stay;
int flag_receboll = NORECE;
int flag_pat = 0; //拍球标志位 
int time_count = 0;
int flag_Send = NoSend; 		//判断可以发射的标志位
/*********** 标志位 *****************/


/**
  * @brief  设置摩擦轮3个本节目电机的目标速度
  * @param  num: 设置目标速度值
  *     @range  -60000 < num < 60000
  * @param  moto[0-2].target_RPM: 电机目标速度
  * @retval none
  */
void FriWheelSpeed_set(int32_t num)
{
	MOTO[0].target_RPM = MOTO[2].target_RPM = num;
	MOTO[1].target_RPM = -num;
}

/**
  * @brief  设置发射目标角度
  * @param  num: 设置目标角度值
  *     @range  0 < num < 30000
  * @param  MOTOR2_t.PS_targetPos: 电机目标角度
  * @retval none
  */
void pitchMotoAngle_set(float num)
{
//	if(num < 30000 && num > 0)
//	{
//		moto[5].target_Angle = num;
//	}
	MOTOR2_t.PS_targetPos = num;
}

void pitch_set(HostPC_Data* car_data)
{
	if(car_data->Car_Order == 'r') MOTOR2_t.PS_targetPos += 6.25f * 0.02f;
	else if(car_data->Car_Order == 'l') MOTOR2_t.PS_targetPos -= 6.25f * 0.02f;
}

void shoot_set(HostPC_Data* car_data)
{
	switch(car_data->Car_Order)
	{
		case '1':
		{
			FriWheelSpeed_set(5000);
			pitchMotoAngle_set(10000);
			break;
		}
		case '2':
		{
			FriWheelSpeed_set(7000);
			pitchMotoAngle_set(10000);
			break;
		}
		case '3':
		{
			FriWheelSpeed_set(9000);
			pitchMotoAngle_set(10000);
			break;
		}
		case '4':
		{
			FriWheelSpeed_set(11000);
			pitchMotoAngle_set(10000);
			break;
		}
		case '5':
		{
			FriWheelSpeed_set(11000);
			pitchMotoAngle_set(10000);
			break;
		}
		case '6':
		{
			FriWheelSpeed_set(11000);
			pitchMotoAngle_set(10000);
			break;
		}
		case '7':
		{
			FriWheelSpeed_set(11000);
			pitchMotoAngle_set(10000);
			break;
		}
		case '8':
		{
			FriWheelSpeed_set(11000);
			pitchMotoAngle_set(10000);
			break;
		}
		default:
			break;
	}
}


