#ifndef __PID_H
#define __PID_H 	
#include <stdint.h>

typedef struct{
	int NowAngle;   			 //��ǰ��е��
	int LastAngle;   			 //��һ��ת�ӻ�е��
	int NowSpeed;          //��ǰ�ٶ�ֵ
	int Now_current;			 //��ǰ����ֵ
	int temperature;			 //��ǰ�¶�ֵ		
	int Last_speed;      	 //�ϴ��ٶ�ֵ
	int Llast_speed;       //�ϴ��ٶ�ֵ
	int round_cnt;         //Ȧ��
	int offset_angle;			 //��ʼ�Ƕ�
	int all_angle;				 //��ת���Ƕ�
	int target_Angle; 		 //Ŀ��Ƕ�
	int target_Speed; 		 //Ŀ��Ƕ�
	int target_Current; 	 //Ŀ�����
	
	int MAXAngle;   			 //λ����λ���ֵ(��)
	int MINAngle;   			 //λ����λ��Сֵ(��)
	
	float Pos_OutputValue;      //���ֵ
	int Inc_OutputValue;      //���ֵ
	float real_Pos_OutputValue; //��ʵλ�����ֵ
	int16_t real_Inc_OutputValue; //��ʵ�ٶ����ֵ
	float Max_Pos_Out;  //���λ�û�������൱�ڴ�������ٶ�
	int Max_Ins_Out;  //����ٶȻ�������������ڲ�����2006��ת�����Ĳ���
	
	float Pos_NowError;         //��ǰƫ��
	float Pos_LastError;        //�ϴ�ƫ��	
	float Pos_LlastError;	    	//���ϴ�ƫ��
	int Inc_NowError;         //��ǰƫ��
	int Inc_LastError;        //�ϴ�ƫ��	
	int Inc_LlastError;	    	//���ϴ�ƫ��

	float  Position_kp ,Position_ki ,Position_kd;       //����λ��ʽPIDϵ��
	float  Increment_kp,Increment_ki,Increment_kd;			//��������ʽPIDϵ��
	float  PosSerial_kp ,PosSerial_ki ,PosSerial_kd;    //����λ��ʽPIDϵ��
	float  IncSerial_kp,IncSerial_ki,IncSerial_kd;			//��������ʽPIDϵ��
	int M3508_Check;
	
	int Mode_choose;
}pid_control;

//extern���������߱������ñ������ڣ��ɵ�����ģ�����ҵ�

extern pid_control moto[8];		//���̵��ٶȽṹ��

#define Max_Integral 20000  //�����޷�
#define Max_Pos_Output 4000     //�ٶ�����
#define Max_Inc_Output 13000    //�������ٶȻ������޷�
#define Limit_Posmax   6000//�ϵ��Լ��ж���λ��������ٶȻ�����жϵ���λֵ

#define mode_Pos		 1  //PIDλ��ģʽ
#define mode_Spd 		 2  //PID�ٶ�ģʽ
#define mode_PosSpd  3  //PID����ģʽ
#define mode_CurZero 4  //�õ���Ϊ��

void DJI_Pid_Init(void);
int16_t Speed_Pid   (pid_control *speed, int set);	//�ٶȻ�
int16_t Position_Pid(pid_control *speed, int set);	//λ�û�

int16_t SpeedSerial_Pid(pid_control *speed, int set);	//�ٶȻ�
float PosSerial_Pid  (pid_control *speed, float set);	//λ�û�
signed long limit_max(signed long x,signed long max,signed long min);
#endif


