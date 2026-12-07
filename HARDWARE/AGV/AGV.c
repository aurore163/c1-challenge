#include "main.h"
#include "math.h"
#define PI 3.14159265358979

static const float g_steer_offset_deg[4] = {4.0f, 130.0f, 59.0f, 210.0f};
 
const float Wheel_R;
const float Robot_R=1;
#define SQUARE(x) ((x)* (x))
Wheel_Data Small_cake;

double calculate_angle(double vx, double vy) 
{
    double angle_degrees = atan2(vx, vy) * (180.0 / PI);
    if (angle_degrees < 0) 
    {
        angle_degrees += 360.0;
    }
    return angle_degrees;
}

static float wrap_angle_0_360(float angle_deg)
{
    while(angle_deg >= 360.0f)
    {
        angle_deg -= 360.0f;
    }
    while(angle_deg < 0.0f)
    {
        angle_deg += 360.0f;
    }
    return angle_deg;
}

static float wrap_error_pm180(float error_deg)
{
    while(error_deg > 180.0f)
    {
        error_deg -= 360.0f;
    }
    while(error_deg <= -180.0f)
    {
        error_deg += 360.0f;
    }
    return error_deg;
}

void rubber_wheel_init(Wheel_Data* wheel,float max_speed)
{
    wheel->Robot_Speed_max = max_speed;
}

void robot_velocity_to_rubber_position_to_wheel_speed(Wheel_Data* robot)//�˶�����
{
    float Vx, Vy, Vw;
    float wheel_vx[4];
    float wheel_vy[4];
    float target_local_deg;
    float current_raw_deg;
    float current_local_deg;
    float error_deg;
    float speed_abs;
    int i;

    Vy = -robot->Robot_in_self.velocity_exp.Vx;
    Vx = robot->Robot_in_self.velocity_exp.Vy;
    Vw = robot->Robot_in_self.velocity_exp.Vw;

    wheel_vx[0] = Vx + Vw * (sqrtf(2.0f) / 2.0f) * Robot_R;
    wheel_vy[0] = Vy - Vw * (sqrtf(2.0f) / 2.0f) * Robot_R;
    wheel_vx[1] = Vx - Vw * (sqrtf(2.0f) / 2.0f) * Robot_R;
    wheel_vy[1] = Vy - Vw * (sqrtf(2.0f) / 2.0f) * Robot_R;
    wheel_vx[2] = Vx - Vw * (sqrtf(2.0f) / 2.0f) * Robot_R;
    wheel_vy[2] = Vy + Vw * (sqrtf(2.0f) / 2.0f) * Robot_R;
    wheel_vx[3] = Vx + Vw * (sqrtf(2.0f) / 2.0f) * Robot_R;
    wheel_vy[3] = Vy + Vw * (sqrtf(2.0f) / 2.0f) * Robot_R;

    for(i = 0; i < 4; i++)
    {
        target_local_deg = (float)calculate_angle(wheel_vx[i], wheel_vy[i]);
        target_local_deg = wrap_angle_0_360(target_local_deg);

        current_raw_deg = (float)moto[4 + i].NowAngle * 360.0f / 8192.0f;
        current_local_deg = wrap_angle_0_360(current_raw_deg - g_steer_offset_deg[i]);

        error_deg = wrap_error_pm180(target_local_deg - current_local_deg);
        speed_abs = sqrtf(SQUARE(wheel_vx[i]) + SQUARE(wheel_vy[i]));

        if(error_deg > 90.0f)
        {
            target_local_deg = wrap_angle_0_360(target_local_deg - 180.0f);
            robot->Wheel_Speed[i] = -speed_abs;
        }
        else if(error_deg < -90.0f)
        {
            target_local_deg = wrap_angle_0_360(target_local_deg + 180.0f);
            robot->Wheel_Speed[i] = -speed_abs;
        }
        else
        {
            robot->Wheel_Speed[i] = speed_abs;
        }

        robot->Wheel_Angle[i] = target_local_deg;
    }
}