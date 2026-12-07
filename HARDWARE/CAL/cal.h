#ifndef _CAL_H
#define _CAL_H

typedef struct
{
	float x;   // m
	float y;   // m
	float yaw; // degree(rad)
} Position;  // unit: m, rad


typedef struct
{
	float Vx;
	float Vy;
	float Vw;
} Velocity; 

typedef struct
{
	float Ax;
	float Ay;
	float Aw;
} Acceleration; 

typedef struct
{
	Position position_now;
	Velocity velocity_now;
	Position position_exp;
	Velocity velocity_exp;
	Position position_last;
	Velocity velocity_last;
	Acceleration acceleration_now;
} Wheel_Pos;

/**
 * @brief ?????
 * @param Robot_in_self ???????????????
 * @param Robot_in_world ???????????????
 * @param Robot_Contorl_Mode ???????
 * @param Wheel_Speed ?????????
 *
 */
typedef struct
{
	Wheel_Pos Robot_in_self;
	Wheel_Pos Robot_in_world;
	float Wheel_Speed[4];
	float Wheel_Angle[4];
	float Wheel_Speed_Abs[4];
	float Wheel_Direction[4];
	float Robot_Speed_max;
	float total_target_angle[3];
	 float Wheel_Target_Angle[3]; // ������ġ����յľ���Ŀ��Ƕȣ���PIDʹ�ã�
    float prev_filtered_angle[3]; // ����һ���ͺ��˲�����ʷֵ
} Wheel_Data;
void World_To_Self(Wheel_Data* robot);
void rubber_wheel_init(Wheel_Data* wheel,float max_speed);
void robot_velocity_to_rubber_position_to_wheel_speed(Wheel_Data* robot);
extern Wheel_Data Car;
extern float Inferior_Arc_Debug_Target_Angle[4];
extern float Inferior_Arc_Debug_Current_Angle[4];
extern float Inferior_Arc_Debug_Error[4];
extern float Inferior_Arc_Debug_Target_After[4];
void Wheel_Speed_SCurve_Reset(float initial_speed);
void Wheel_Speed_SCurve_Apply(Wheel_Data* robot, float dt_s, int force_zero_target);
void Wheel_Speed_Startup_Stabilize(Wheel_Data* robot, float dt_s, int is_stop_cmd);
void Inferior_Arc(Wheel_Data* robot);
float smooth_angle(float new_angle, float* history);
float calculate_angle(float x, float y);
static float Angle_Normalize(float angle);
float Inferior_Arc_Correct(float current_angle, float target_angle);
#endif






