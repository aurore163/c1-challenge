#include "main.h"
#include "math.h"

#define PI 3.14159265358979
 
const float Wheel_R;
const float Robot_R = 0.30022;//3��  �Ķ�:0.30884;//0.218.4  218.4
#define SQUARE(x) ((x)* (x))
Wheel_Data Car;
float Inferior_Arc_Debug_Target_Angle[4] = {0.0f};
float Inferior_Arc_Debug_Current_Angle[4] = {0.0f};
float Inferior_Arc_Debug_Error[4] = {0.0f};
float Inferior_Arc_Debug_Target_After[4] = {0.0f};
#define STEER_WHEEL_NUM 3        // �����֣�������0-2��
#define  M_PI 3.14159265358979
#define POWER_WHEEL_OFFSET 4     // ������ƫ�ƣ�������i��������i+4��
#define ANGLE_MIN 0.0f        // ��һ������
#define ANGLE_MAX 360.0f         // ��һ������
#define ANGLE_DEAD_ZONE      5.0f      // �Ƕ���������5���ڲ����������ⶶ��/��ת
#define ANGLE_CYCLE 360.0f       // �Ƕ�����
#define ERROR_THRESHOLD 95.0f    // �ӻ�����������
#define HALF_ANGLE_CYCLE     180.0f 
#define MAX_CORRECT_TIMES 3
#define INFERIOR_ARC_DEBUG_RIGHT_FRONT 0
#define INFERIOR_ARC_SWITCH_MARGIN_DEG 6.0f
#define INFERIOR_ARC_SWITCH_CONFIRM_COUNT 5U
// ��е��λ��ǰ������Ӧ�ĽǶ�ƫ�ƣ���ԭʼ�Ƕ�ת��������

void rubber_wheel_init(Wheel_Data* wheel,float max_speed)
{
    wheel->Robot_Speed_max = max_speed;
}
const float WHEEL_ZERO_OFFSET[3] = {184.0f, 20.6f, 267.9f};  // ��1����2����3����λƫ��

#define DRIVE_WHEEL_NUM 4
#define SCURVE_EPS_MPS 0.008f
#define SCURVE_ACCEL_TIME_MIN_S 0.08f
#define SCURVE_ACCEL_TIME_MAX_S 0.35f
#define SCURVE_ACCEL_TIME_GAIN_S_PER_MPS 0.10f
#define SCURVE_BRAKE_TIME_MIN_S 0.05f
#define SCURVE_BRAKE_TIME_MAX_S 0.20f
#define SCURVE_BRAKE_TIME_GAIN_S_PER_MPS 0.06f
#define SCURVE_BRAKE_SNAP_MPS 0.08f
#define REVERSAL_ENTER_MPS 0.28f
#define REVERSAL_EXIT_MPS 0.08f
#define STARTUP_ALIGN_FREE_DEG 8.0f
#define STARTUP_ALIGN_LIMIT_DEG 28.0f
#define STARTUP_ALIGN_MIN_SCALE 0.40f

typedef struct
{
    float start_speed;
    float target_speed;
    float current_speed;
    float progress;
    float duration_s;
    uint8_t active;
} WheelSpeedSCurveState;

static WheelSpeedSCurveState g_wheel_scurve[DRIVE_WHEEL_NUM] = {0};
static uint8_t g_reverse_hold = 0;

static float Wheel_SCurve_Clamp(float value, float min_value, float max_value)
{
    if(value < min_value)
    {
        return min_value;
    }
    if(value > max_value)
    {
        return max_value;
    }
    return value;
}

static float Wheel_SCurve_SmoothStep(float t)
{
    return t * t * (3.0f - 2.0f * t);
}

void Wheel_Speed_SCurve_Reset(float initial_speed)
{
    int i;

    g_reverse_hold = 0;

    for(i = 0; i < DRIVE_WHEEL_NUM; i++)
    {
        g_wheel_scurve[i].start_speed = initial_speed;
        g_wheel_scurve[i].target_speed = initial_speed;
        g_wheel_scurve[i].current_speed = initial_speed;
        g_wheel_scurve[i].progress = 1.0f;
        g_wheel_scurve[i].duration_s = SCURVE_ACCEL_TIME_MIN_S;
        g_wheel_scurve[i].active = 0;
    }
}

void Wheel_Speed_SCurve_Apply(Wheel_Data* robot, float dt_s, int force_zero_target)
{
    int i;
    float raw_target[DRIVE_WHEEL_NUM];

    if(robot == 0)
    {
        return;
    }

    if(dt_s <= 0.0f)
    {
        dt_s = 0.01f;
    }

    for(i = 0; i < DRIVE_WHEEL_NUM; i++)
    {
        raw_target[i] = force_zero_target ? 0.0f : robot->Wheel_Speed[i];
    }

    if(force_zero_target != 0)
    {
        g_reverse_hold = 0;
    }
    else
    {
        if(g_reverse_hold == 0)
        {
            for(i = 0; i < DRIVE_WHEEL_NUM; i++)
            {
                if((raw_target[i] * g_wheel_scurve[i].current_speed < 0.0f) &&
                   (fabsf(raw_target[i]) > REVERSAL_ENTER_MPS) &&
                   (fabsf(g_wheel_scurve[i].current_speed) > REVERSAL_ENTER_MPS))
                {
                    g_reverse_hold = 1;
                    break;
                }
            }
        }

        if(g_reverse_hold != 0)
        {
            uint8_t all_zero_like = 1;

            for(i = 0; i < DRIVE_WHEEL_NUM; i++)
            {
                if(fabsf(g_wheel_scurve[i].current_speed) > REVERSAL_EXIT_MPS)
                {
                    all_zero_like = 0;
                    break;
                }
            }

            if(all_zero_like != 0)
            {
                g_reverse_hold = 0;
            }
        }
    }

    for(i = 0; i < DRIVE_WHEEL_NUM; i++)
    {
        float target_speed = ((force_zero_target != 0) || (g_reverse_hold != 0)) ? 0.0f : raw_target[i];
        WheelSpeedSCurveState* state = &g_wheel_scurve[i];

        if(fabsf(target_speed - state->target_speed) > SCURVE_EPS_MPS)
        {
            float delta_abs;
            float min_time_s;
            float max_time_s;
            float gain_time_s_per_mps;
            uint8_t is_braking;

            state->start_speed = state->current_speed;
            state->target_speed = target_speed;
            state->progress = 0.0f;
            delta_abs = fabsf(state->target_speed - state->start_speed);

            is_braking = 0;
            if((force_zero_target != 0) || (g_reverse_hold != 0))
            {
                is_braking = 1;
            }
            else if(fabsf(state->target_speed) + SCURVE_EPS_MPS < fabsf(state->start_speed))
            {
                is_braking = 1;
            }

            if(is_braking != 0)
            {
                min_time_s = SCURVE_BRAKE_TIME_MIN_S;
                max_time_s = SCURVE_BRAKE_TIME_MAX_S;
                gain_time_s_per_mps = SCURVE_BRAKE_TIME_GAIN_S_PER_MPS;
            }
            else
            {
                min_time_s = SCURVE_ACCEL_TIME_MIN_S;
                max_time_s = SCURVE_ACCEL_TIME_MAX_S;
                gain_time_s_per_mps = SCURVE_ACCEL_TIME_GAIN_S_PER_MPS;
            }

            state->duration_s = Wheel_SCurve_Clamp(min_time_s + delta_abs * gain_time_s_per_mps,
                                                   min_time_s,
                                                   max_time_s);
            state->active = 1;
        }

        if(state->active != 0)
        {
            float t;

            state->progress += dt_s / state->duration_s;
            if(state->progress >= 1.0f)
            {
                state->progress = 1.0f;
                state->active = 0;
            }

            t = Wheel_SCurve_SmoothStep(state->progress);
            state->current_speed = state->start_speed +
                                   (state->target_speed - state->start_speed) * t;

            if(fabsf(state->target_speed - state->current_speed) < SCURVE_EPS_MPS)
            {
                state->current_speed = state->target_speed;
                state->active = 0;
            }

            if((fabsf(state->target_speed) < SCURVE_EPS_MPS) &&
               (fabsf(state->current_speed) < SCURVE_BRAKE_SNAP_MPS))
            {
                state->current_speed = 0.0f;
                state->target_speed = 0.0f;
                state->progress = 1.0f;
                state->active = 0;
            }
        }
        else
        {
            state->current_speed = state->target_speed;
        }

        robot->Wheel_Speed[i] = state->current_speed;
    }
}

void Wheel_Speed_Startup_Stabilize(Wheel_Data* robot, float dt_s, int is_stop_cmd)
{
    int i;
    int steer_motor_indices[4] = {5, 6, 4, 7};

    if(robot == 0)
    {
        return;
    }

    (void)dt_s;

    if(is_stop_cmd != 0)
    {
        return;
    }

    for(i = 0; i < DRIVE_WHEEL_NUM; i++)
    {
        float current_angle;
        float target_angle;
        float abs_error;
        float scale;

        current_angle = moto[steer_motor_indices[i]].NowAngle * 360.0f / 8192.0f;
        target_angle = fmodf(robot->Wheel_Angle[i], ANGLE_CYCLE);
        if(target_angle < 0.0f)
        {
            target_angle += ANGLE_CYCLE;
        }

        abs_error = fabsf(Angle_Normalize(target_angle - current_angle));

        if(abs_error <= STARTUP_ALIGN_FREE_DEG)
        {
            scale = 1.0f;
        }
        else if(abs_error >= STARTUP_ALIGN_LIMIT_DEG)
        {
            scale = STARTUP_ALIGN_MIN_SCALE;
        }
        else
        {
            float ratio = (abs_error - STARTUP_ALIGN_FREE_DEG) /
                          (STARTUP_ALIGN_LIMIT_DEG - STARTUP_ALIGN_FREE_DEG);
            scale = 1.0f - ratio * (1.0f - STARTUP_ALIGN_MIN_SCALE);
        }

        robot->Wheel_Speed[i] *= scale;
    }
}

float calculate_angle(float x, float y)
{
    float angle = atan2f(y, x) * 180.0f / M_PI;
    return (angle >= 0.0f) ? angle : (angle + ANGLE_CYCLE);
}

void robot_velocity_to_rubber_position_to_wheel_speed(Wheel_Data* robot)
{
    float Vy;
    float Vx;
    float Vw;
    const float sin45 = 0.70710678f;
    const float cos45 = 0.70710678f;
    float v0x;
    float v0y;
    float v1x;
    float v1y;
    float v2x;
    float v2y;
    float v3x;
    float v3y;
    int i;

    if(robot == 0)
    {
        return;
    }

    Vy = robot->Robot_in_self.velocity_exp.Vy;
    Vx = robot->Robot_in_self.velocity_exp.Vx;
    Vw = -robot->Robot_in_self.velocity_exp.Vw;

    robot->Robot_Speed_max = 10000.0f;

    v0x = Vx - Vw * Robot_R * sin45;
    v0y = Vy - Vw * Robot_R * cos45;
    v1x = Vx + Vw * Robot_R * sin45;
    v1y = Vy - Vw * Robot_R * cos45;
    v2x = Vx + Vw * Robot_R * sin45;
    v2y = Vy + Vw * Robot_R * cos45;
    v3x = Vx - Vw * Robot_R * sin45;
    v3y = Vy + Vw * Robot_R * cos45;

    robot->Wheel_Angle[2] = calculate_angle(v2x, v2y);
    robot->Wheel_Angle[0] = calculate_angle(v0x, v0y);
    robot->Wheel_Angle[1] = calculate_angle(v1x, v1y);
    robot->Wheel_Angle[3] = calculate_angle(v3x, v3y);

    for(i = 0; i < DRIVE_WHEEL_NUM; i++)
    {
        robot->Wheel_Angle[i] = fmodf(robot->Wheel_Angle[i], ANGLE_CYCLE);
        if(robot->Wheel_Angle[i] < 0.0f)
        {
            robot->Wheel_Angle[i] += ANGLE_CYCLE;
        }
    }

    robot->Wheel_Speed[1] = sqrtf(SQUARE(v1x) + SQUARE(v1y));
    robot->Wheel_Speed[2] = sqrtf(SQUARE(v2x) + SQUARE(v2y));
    robot->Wheel_Speed[3] = sqrtf(SQUARE(v3x) + SQUARE(v3y));
    robot->Wheel_Speed[0] = sqrtf(SQUARE(v0x) + SQUARE(v0y));

    for(i = 0; i < DRIVE_WHEEL_NUM; i++)
    {
        if(robot->Wheel_Speed[i] > robot->Robot_Speed_max)
        {
            robot->Wheel_Speed[i] = robot->Robot_Speed_max;
        }
    }
}

static float Angle_Normalize(float angle)
{
    angle = fmodf(angle, ANGLE_CYCLE);
    if(angle > HALF_ANGLE_CYCLE)
    {
        angle -= ANGLE_CYCLE;
    }
    else if(angle < -HALF_ANGLE_CYCLE)
    {
        angle += ANGLE_CYCLE;
    }

    return angle;
	}
void Inferior_Arc(Wheel_Data* robot)
{
    int steer_motor_indices[4] = {5, 6, 4, 7};
    float Error = 0.0f;
    float compare = 1.0f;
    int i;

    if(robot == 0)
    {
        return;
    }

    for(i = 0; i < 4; i++)
    {
        int steer_idx = steer_motor_indices[i];
        float current_angle = moto[steer_idx].NowAngle * 360.0f / 8192.0f;
        float target_angle = fmodf(robot->Wheel_Angle[i], ANGLE_CYCLE);

        if(target_angle < 0.0f)
        {
            target_angle += ANGLE_CYCLE;
        }

        Inferior_Arc_Debug_Target_Angle[i] = target_angle;
        Inferior_Arc_Debug_Current_Angle[i] = current_angle;

        Error = fabsf(target_angle - current_angle);
        Inferior_Arc_Debug_Error[i] = Error;

        if(target_angle <= current_angle)
        {
            compare = 1.0f;
        }
        else
        {
            compare = -1.0f;
        }

        if(Error >= 270.0f)
        {
            target_angle = target_angle + compare * ANGLE_CYCLE;
        }


        else if(Error > 90.0f)
        {
            target_angle = target_angle + compare * HALF_ANGLE_CYCLE;
            robot->Wheel_Speed[i] = -robot->Wheel_Speed[i];
        }

        if(target_angle > ANGLE_CYCLE)
        {
            target_angle = target_angle - ANGLE_CYCLE;
        }

        Error = fabsf(target_angle - current_angle);
        if(target_angle <= current_angle)
        {
            compare = 1.0f;
        }
        else
        {
            compare = -1.0f;
        }

        if(Error > 90.0f)
        {
            target_angle = target_angle + compare * HALF_ANGLE_CYCLE;
            robot->Wheel_Speed[i] = -robot->Wheel_Speed[i];
        }

        Error = fabsf(target_angle - current_angle);
        if(target_angle <= current_angle)
        {
            compare = 1.0f;
        }
        else
        {
            compare = -1.0f;
        }

        if(Error > 90.0f)
        {
            target_angle = target_angle + compare * HALF_ANGLE_CYCLE;
            robot->Wheel_Speed[i] = -robot->Wheel_Speed[i];
        }

        Inferior_Arc_Debug_Target_After[i] = target_angle;
        robot->Wheel_Angle[i] = target_angle;
    }
}
