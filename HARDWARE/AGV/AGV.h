#ifndef _CAL_H
#define _CAL_H

/*
* ???????
*    0     3
*	 1     2
* 
* self_pos
*         X
*         | 
*      z<-|
* Y<------ 
* 
* world_pos 
* Y   
* | 
* |<-z
* ------>X
* 
* 
*/

/**
 * @brief ????
 * @param x x??,m
 * @param y y??,m
 * @param yaw ???,rad
 */
typedef struct
{
	float x;   // m
	float y;   // m
	float yaw; // degree(rad)
} Position;  // unit: m, rad

/**
 * @brief ????
 * @param Vx x????,m/s
 * @param Vy y????,m/s
 * @param Vw ?????,rad/s
 * @note Robot.Robot_in_self.velocity_exp. Robot?Robot_INFO??
 */
typedef struct
{
	float Vx;
	float Vy;
	float Vw;
} Velocity; // unit: m/s, rad/s

/**
 * @brief ?????
 * @param Ax x?????,m/s^2
 * @param Ay y?????,m/s^2
 * @param Aw ??????,rad/s^2
 */
typedef struct
{
	float Ax;
	float Ay;
	float Aw;
} Acceleration; // unit: m/s^2, rad/s^2

/**
 * @brief ???????
 * @param position_now ??????
 * @param velocity_now ??????
 * @param position_exp ??????
 * @param velocity_exp ??????
 * @param position_last ???????
 * @param velocity_last ???????
 * @param acceleration_now ???????
 *
 */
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
} Wheel_Data;
double calculate_angle(double vx, double vy);
void World_To_Self(Wheel_Data* robot);
void rubber_wheel_init(Wheel_Data* wheel,float max_speed);
void robot_velocity_to_rubber_position_to_wheel_speed(Wheel_Data* robot);
extern Wheel_Data Car;
#endif