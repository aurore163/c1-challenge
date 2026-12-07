#include "main.h"

static float limit_max_float(float x, float max, float min)
{
    if(x > max)
        return max;
    if(x < min)
        return min;
    return x;
}
pid_control moto[8];	//��ŵ��PID����

void DJI_Pid_Init()
{
	int i; 
	
	
	
	/***************************  ����Pid ******************************************/
	//Ө�����Ե��Ĵ��� Increment_kp = 4.7f, Increment_ki = 0.5f; Position_kp = 8.0f , Position_kd = 12.0f;
	
	moto[0].IncSerial_kp = 3.0f;
	moto[0].IncSerial_ki = 0.57f;
	moto[0].IncSerial_kd = 0.0f;//�ٶȻ�PID����
			moto[0].PosSerial_kp = 70.0f;
			moto[0].PosSerial_ki = 0.0f;
			moto[0].PosSerial_kd = 600.0f;//λ�û�PID����
	moto[0].Max_Pos_Out = 4000; //����ٶȣ�����PIDλ�û�����޷���
	
	moto[1].IncSerial_kp = 3.0f;
	moto[1].IncSerial_ki = 0.57f;
	moto[1].IncSerial_kd = 0.0f;//�ٶȻ�PID����
			moto[1].PosSerial_kp = 70.0f;
			moto[1].PosSerial_ki = 0.0f;
			moto[1].PosSerial_kd = 600.0f;//λ�û�PID����
	moto[1].Max_Pos_Out = 4000; //����ٶȣ�����PIDλ�û�����޷���
	
	moto[2].IncSerial_kp = 3.0f;
	moto[2].IncSerial_ki = 0.57f;
	moto[2].IncSerial_kd = 0.0f;//�ٶȻ�PID����
			moto[2].PosSerial_kp = 70.0f;
			moto[2].PosSerial_ki = 0.0f;
			moto[2].PosSerial_kd = 600.0f;//λ�û�PID����
	moto[2].Max_Pos_Out = 4000; //����ٶȣ�����PIDλ�û�����޷���
	
	moto[3].IncSerial_kp = 3.0f;
	moto[3].IncSerial_ki = 0.57f;
	moto[3].IncSerial_kd = 0.0f;//�ٶȻ�PID����
			moto[3].PosSerial_kp = 70.0f;
			moto[3].PosSerial_ki = 0.0f;
			moto[3].PosSerial_kd = 600.0f;//λ�û�PID����
	moto[3].Max_Pos_Out = 4000; //����ٶȣ�����PIDλ�û�����޷���
	
	moto[4].IncSerial_kp = 47.0f;//45
	moto[4].IncSerial_ki = 27.8f;
	moto[4].IncSerial_kd = 22.0f;//�ٶȻ�PID����
			moto[4].PosSerial_kp = 6.0f;
			moto[4].PosSerial_ki = 0.0f;
			moto[4].PosSerial_kd = 0.0f;//λ�û�PID����
	moto[4].Max_Pos_Out = 20000; //����ٶȣ�����PIDλ�û�����޷���

	moto[5].IncSerial_kp = 47.0f;
	moto[5].IncSerial_ki = 27.8f;
	moto[5].IncSerial_kd = 22.0f;//�ٶȻ�PID����
			moto[5].PosSerial_kp = 6.0f;
			moto[5].PosSerial_ki = 0.0f;
			moto[5].PosSerial_kd = 0.0f;//λ�û�PID����
	moto[5].Max_Pos_Out = 20000; //����ٶȣ�����PIDλ�û�����޷���
	
	
	moto[6].IncSerial_kp = 47.0f;
	moto[6].IncSerial_ki = 27.8f;
	moto[6].IncSerial_kd = 22.0f;//�ٶȻ�PID����
			moto[6].PosSerial_kp = 6.0f;
			moto[6].PosSerial_ki = 0.0f;
			moto[6].PosSerial_kd = 0.0f;//λ�û�PID����
	moto[6].Max_Pos_Out = 20000; //����ٶȣ�����PIDλ�û�����޷���
	
	moto[7].IncSerial_kp = 47.0f;
	moto[7].IncSerial_ki = 27.8f;
	moto[7].IncSerial_kd = 22.0f;//�ٶȻ�PID����
			moto[7].PosSerial_kp = 6.0f;
			moto[7].PosSerial_ki = 0.0f;
			moto[7].PosSerial_kd = 0.0f;//λ�û�PID����
	moto[7].Max_Pos_Out = 20000; //����ٶȣ�����PIDλ�û�����޷���
	
	
//// �Լ����Ĵ���PID��һ�� Increment_kp = 1.8f, Increment_ki = 0.1f, Increment_kd = 0.11f;  Position_kp = 10.0f; Position_kd = 250.0f;
////	moto[7].Increment_kp = 1.8f;
////	moto[7].Increment_ki = 0.1f;
////	moto[7].Increment_kd = 0.11f;//�ٶȻ�PID����
////				
////			moto[7].Position_kp = 10.0f;
////			moto[7].Position_ki = 0.0f;
////			moto[7].Position_kd = 250.0f;	//λ�û�PID����			
	/***************************  ����Pid ******************************************/
	
	
/***************************  ����Pid ******************************************/
	//�ĸ����
	moto[0].Increment_kp = 6.5f;
	moto[0].Increment_ki = 0.5f;
	moto[0].Increment_kd = 0.0f;//�ٶȻ�PID����
	
	moto[1].Increment_kp = 6.5f;
	moto[1].Increment_ki = 0.5f;
	moto[1].Increment_kd = 0.0f;//�ٶȻ�PID����
	
	moto[2].Increment_kp = 6.5;
	moto[2].Increment_ki = 0.5f;
	moto[2].Increment_kd = 0.0f;//�ٶȻ�PID����   //4 5 7 pid 5.0 0.57 70 600 
	
	moto[3].Increment_kp = 6.5;
	moto[3].Increment_ki = 0.5f;
	moto[3].Increment_kd = 0.0f;//�ٶȻ�PID����
	
	moto[4].Increment_kp = 0.5f;
	moto[4].Increment_ki = 0.3f;
	moto[4].Increment_kd = 0.0f;//�ٶȻ�PID����
	
	moto[5].Increment_kp = 0.0f;
	moto[5].Increment_ki = 0.f;
	moto[5].Increment_kd = 0.0f;//�ٶȻ�PID����
	
	moto[6].Increment_kp = 5.0;
	moto[6].Increment_ki = 0.55f;
	moto[6].Increment_kd = 0.0f;//�ٶȻ�PID����
	
	moto[7].Increment_kp = 0.5;
	moto[7].Increment_ki = 0.55f;
	moto[7].Increment_kd = 0.0f;//�ٶȻ�PID����
				moto[0].Position_kp = 70.0f;
				moto[0].Position_ki = 0.0f;
				moto[0].Position_kd = 600.0f;	//λ�û�PID����
			
				moto[1].Position_kp = 70.0f;
				moto[1].Position_ki = 0.0f;
				moto[1].Position_kd = 600.0f;	//λ�û�PID����
				
				moto[2].Position_kp = 70.0f;
				moto[2].Position_ki = 0.0f;
				moto[2].Position_kd = 600.0f;	//λ�û�PID����
			
				moto[3].Position_kp = 70.0f;
				moto[3].Position_ki = 0.0f;
				moto[3].Position_kd = 600.0f;	//λ�û�PID����
				
				moto[4].Position_kp = 6.0f;
				moto[4].Position_ki = 0.0f;
				moto[4].Position_kd = 0.0f;	//λ�û�PID����
			
				moto[5].Position_kp = 70.0f;
				moto[5].Position_ki = 0.0f;
				moto[5].Position_kd = 600.0f;	//λ�û�PID����
				
				moto[6].Position_kp = 70.0f;
				moto[6].Position_ki = 0.0f;
				moto[6].Position_kd = 600.0f;	//λ�û�PID����
			
				moto[7].Position_kp = 70.0f;
				moto[7].Position_ki = 0.0f;
				moto[7].Position_kd = 0.0f;	//λ�û�PID����
/***************************  ����Pid ******************************************/

	for(i=0;i<8;i++)
	{
	  moto[i].NowSpeed		 = moto[i].Last_speed		 = moto[i].Llast_speed    = 0;
		moto[i].Inc_NowError = moto[i].Inc_LastError = moto[i].Inc_LlastError = 0;
		moto[i].Pos_NowError = moto[i].Pos_LastError = moto[i].Pos_LlastError = 0;
		moto[i].target_Angle = moto[i].target_Speed  = moto[i].target_Current = 0;
		moto[i].Max_Ins_Out = 4000;
		//ģʽ��ʼ������
		moto[i].Mode_choose = mode_PosSpd;
	}
	
	
}

#define ABS(x)		((x>0)? (x): (-x)) 
int abs_limit(int a, int ABS_MAX)
{
    if(a > ABS_MAX)
        a = ABS_MAX;
    if(a < -ABS_MAX)
       a = -ABS_MAX;
		return a;
}

int16_t Position_Pid (pid_control *speed,int set) //λ��PID    //λ��ʽPID
{
	static int iError;
	int pError,dError;
	
	speed->Pos_NowError = set-speed->all_angle;
	
	/****************************************************************/     //����/*
	if(ABS(speed->Pos_NowError) <= 1){speed->real_Pos_OutputValue=0;	return speed->real_Pos_OutputValue;}
	/****************************************************************/
	pError  = speed->Pos_NowError;
	iError += speed->Pos_NowError;	
	iError  = limit_max_float(iError, Max_Integral, -Max_Integral);            //�����޷�/*
	dError  = speed->Pos_NowError - speed->Pos_LastError;
	
	speed->Pos_OutputValue = speed->Position_kp * pError 
												 + speed->Position_ki * iError
												 + speed->Position_kd * dError;
	speed->Pos_OutputValue = limit_max(speed->Pos_OutputValue,Limit_Posmax,-Limit_Posmax);      //����޷�/*
	
	speed->real_Pos_OutputValue = speed->Pos_OutputValue;

	speed->Pos_LlastError  = speed->Pos_LastError;		//��������
	speed->Pos_LastError   = speed->Pos_NowError;
	
	return speed->real_Pos_OutputValue;			/*���Ż�*/
	
}
	
int16_t Speed_Pid(pid_control *speed,int set)//�ٶ�PID  //����ʽPID
{
	int pError,dError,iError,incrementValue;
	speed->Inc_NowError = set - speed->NowSpeed;	
	
	pError = speed->Inc_NowError - speed->Inc_LastError;	
	iError = speed->Inc_NowError;
	dError = speed->Inc_NowError - 2*speed->Inc_LastError + speed->Inc_LlastError;
	
	incrementValue = speed->Increment_kp * pError 
								 + speed->Increment_ki * iError 
								 + speed->Increment_kd * dError;
	
	speed->Inc_OutputValue += incrementValue;	
	speed->Inc_OutputValue  = limit_max(speed->Inc_OutputValue,speed->Max_Ins_Out,-speed->Max_Ins_Out); 
	
	speed->Inc_LlastError  = speed->Inc_LastError;	
	speed->Inc_LastError 	 = speed->Inc_NowError;
	
	speed->real_Inc_OutputValue=(int16_t)speed->Inc_OutputValue;
	return speed->real_Inc_OutputValue;		/*���Ż�*/
	
}

int16_t SpeedSerial_Pid(pid_control *speed, int set)	//�ٶȴ�����
{
	int pError,dError,iError,incrementValue;
	speed->Inc_NowError = set - speed->NowSpeed;	
	pError = speed->Inc_NowError - speed->Inc_LastError;	
	iError = speed->Inc_NowError;
	dError = speed->Inc_NowError - 2*speed->Inc_LastError + speed->Inc_LlastError;
	incrementValue = speed->IncSerial_kp * pError 
								 + speed->IncSerial_ki * iError 
								 + speed->IncSerial_kd * dError;
	
	speed->Inc_OutputValue += incrementValue;	
	speed->Inc_OutputValue  = limit_max(speed->Inc_OutputValue,Max_Inc_Output,-Max_Inc_Output); 
	
	speed->Inc_LlastError  = speed->Inc_LastError;	
	speed->Inc_LastError 	 = speed->Inc_NowError;
	
	speed->real_Inc_OutputValue=(int16_t)speed->Inc_OutputValue;

	return speed->real_Inc_OutputValue;		/*���Ż�*/
}
float PosSerial_Pid  (pid_control *speed, float set)	//λ�ô�����
{
	static float iError;
	float pError,dError;
	
	speed->Pos_NowError = set - ((float)speed->NowAngle * 360.0f / 8192.0f);
	/****************************************************************/     //����/*
	if(speed->Pos_NowError>180) speed->Pos_NowError-=360;
	else if(speed->Pos_NowError<-180) speed->Pos_NowError+=360;
	if(ABS(speed->Pos_NowError) <= 0.3){speed->real_Pos_OutputValue=0;	return speed->real_Pos_OutputValue;}

	/****************************************************************/
	pError  = speed->Pos_NowError;
	iError += speed->Pos_NowError;	
	iError  = limit_max_float(iError, Max_Integral, -Max_Integral);            //�����޷�/*
	dError  = speed->Pos_NowError - speed->Pos_LastError;
	
	speed->Pos_OutputValue = speed->PosSerial_kp * pError 
												 + speed->PosSerial_ki * iError
												 + speed->PosSerial_kd * dError;
	speed->Pos_OutputValue = limit_max_float(speed->Pos_OutputValue, speed->Max_Pos_Out, -speed->Max_Pos_Out);      //����޷�/*
	
	speed->real_Pos_OutputValue = speed->Pos_OutputValue;

	speed->Pos_LlastError  = speed->Pos_LastError;		//��������
	speed->Pos_LastError   = speed->Pos_NowError;
	
	return speed->real_Pos_OutputValue;			/*���Ż�*/
	
}

signed long limit_max(signed long x,signed long max,signed long min)
{
	if(x>max)
		x=max;
	else if(x<min)
		x=min;
	return x;
}

