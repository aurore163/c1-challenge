#ifndef PATH_PLANNING_H
#define PATH_PLANNING_H

#include "AGV.h"

typedef struct
{
    float coordinate[2]; //当前坐标  x coordinate[0]  y coordinate[1]
    float target[2];     //目标坐标  x target[0]      y target[1]
    float distance;      //与目标之间的直线距离
    float angleDegrees;  //与目标的角度
    float speed_x;
    float speed_y;
    float dist;
    float target_dis;
    float target_speed;
    float a;
    float target_angle;

}path_planning;



extern path_planning PathPlanning[8];
void PathPlanning_Init(void);
void PathPlanning_all_Init(void);
void PathPlanning_try_Init(void);
void Bascket_all_Init(void);
void Pathplanning_get(path_planning *pathplanning);
void dt35_init(void);
void dt35_poll(void);
uint8_t dt35_is_online(void);
float dt35_get_distance_m(void);
float angle_get(void);
float distance_get(void);
float angle_back_get(void);
float pian_angle_get(void);
float angle_all_get(void);
#endif //PATH_PLANNING_H
