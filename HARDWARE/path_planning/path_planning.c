#include <stdio.h>
#include "main.h"

path_planning PathPlanning[8];
extern  Chassis_MOTO MOTO[8];

#define DT35_UART_OFFLINE_TIMEOUT_MS 200U
/* DT35 serial output is treated as millimeters by default. Change to 1.0f if your sensor already outputs meters. */
#define DT35_DISTANCE_SCALE_TO_M 0.001f
#define DT35_UART_FRAME_CNT uart7_rx_frame_cnt
#define DT35_UART_RX_BUF usart_data7

typedef struct
{
    float distance_m;
    uint8_t online;
    uint32_t last_frame_cnt;
    TickType_t last_update_tick;
} dt35_state_t;

static dt35_state_t g_dt35 = {0};

static int dt35_parse_ascii_distance(const uint8_t *buf, float *value)
{
    const char *p;
    char *end_ptr;

    if((buf == NULL) || (value == NULL))
    {
        return 0;
    }

    p = (const char *)buf;
    while(*p != '\0')
    {
        if(((*p >= '0') && (*p <= '9')) || (*p == '+') || (*p == '-') || (*p == '.'))
        {
            float parsed = strtof(p, &end_ptr);
            if(end_ptr != p)
            {
                *value = parsed;
                return 1;
            }
        }
        p++;
    }

    return 0;
}

void dt35_init(void)
{
    g_dt35.distance_m = 0.0f;
    g_dt35.online = 0U;
    g_dt35.last_frame_cnt = 0U;
    g_dt35.last_update_tick = 0U;
}

void dt35_poll(void)
{
    uint32_t frame_cnt_snapshot = DT35_UART_FRAME_CNT;

    if(frame_cnt_snapshot != g_dt35.last_frame_cnt)
    {
        float raw_distance = 0.0f;

        g_dt35.last_frame_cnt = frame_cnt_snapshot;
        if(dt35_parse_ascii_distance(DT35_UART_RX_BUF, &raw_distance) != 0)
        {
            g_dt35.distance_m = raw_distance * DT35_DISTANCE_SCALE_TO_M;
            g_dt35.online = 1U;
            g_dt35.last_update_tick = xTaskGetTickCount();
        }
    }

    if((g_dt35.online != 0U) &&
       ((xTaskGetTickCount() - g_dt35.last_update_tick) > pdMS_TO_TICKS(DT35_UART_OFFLINE_TIMEOUT_MS)))
    {
        g_dt35.online = 0U;
    }
}

uint8_t dt35_is_online(void)
{
    dt35_poll();
    return g_dt35.online;
}

float dt35_get_distance_m(void)
{
    dt35_poll();
    return g_dt35.distance_m;
}

/*******************************半场篮筐位置************************************/
// float target_angle_x =  1.505f;
// float target_angle_y = -1.25f;

// float target_angle_x =  4.0f;        //以全场启动
// float target_angle_y =  0.995f;

// float target_angle_x = -0.995f;//-0.965f;//-0.995f;        //以全场启动 x朝对面
// float target_angle_y =  4.0f;//3.988f;//4.0f;

float target_angle_x = 4.0f; //-0.995f;        //以全场启动  y朝着对面
float target_angle_y = 0.995f; //4.0f; 1.025

/*******************************半场篮筐位置************************************/

/*******************************全场篮筐位置************************************/
float target_all_y =  14.005f;
float target_all_x =  4.0f;
/*******************************全场篮筐位置************************************/

 
/*******************************半场篮筐位置************************************/
void PathPlanning_Init(void)
{
    switch(car_order.car_point)
    {
    case 0:
    case 1:
        {
            PathPlanning[0].target[0] = -0.8f;
            PathPlanning[0].target[1] = 0.83f;

        }
    case 2:
        {
            PathPlanning[1].target[0] = -2.5f;
            PathPlanning[1].target[1] = 0.83f;

        }
    case 3:
        {
            PathPlanning[2].target[0] = -2.5f;
            PathPlanning[2].target[1] = -1.235f;

        }
    case 4:
        {
            PathPlanning[3].target[0] = -2.5f;
            PathPlanning[3].target[1] = -3.3f;

        }
    case 5:
        {
            PathPlanning[4].target[0] = -0.8f;
            PathPlanning[4].target[1] = -3.3f;

        }
    case 6:
        {
            PathPlanning[5].target[0] = 0.0f;
            PathPlanning[5].target[1] = -2.5f;
        }
    case 7:
        {
            PathPlanning[6].target[0] = 0.0f;
            PathPlanning[6].target[1] = -1.25f;
        }
    case 8:
        {
            PathPlanning[7].target[0] = -2.20f;
            PathPlanning[7].target[1] = -1.235f;
        }
    case 9:
        {
            PathPlanning[8].target[0] = 0.0f;
            PathPlanning[8].target[1] = 0.0f;
        }
    }
}
/*******************************半场篮筐位置************************************/

/*******************************晋级赛投篮位置************************************/
void Bascket_all_Init(void)
{
    switch(car_order.car_point)
    {
    case 0:
    case 1:
        {
            PathPlanning[0].target[1] = 0.5f;
            PathPlanning[0].target[0] = -0.5f;

        }
    case 2:
        {
            PathPlanning[1].target[1] = 6.175f;
            PathPlanning[1].target[0] = -0.4f;

        }
    case 3:
        {
            PathPlanning[2].target[1] = 7.7f;
            PathPlanning[2].target[0] = -2.5f;

        }
    case 4:
        {
            PathPlanning[3].target[1] = 5.15f;
            PathPlanning[3].target[0] = -0.825f;

        }
    case 5:
        {
            PathPlanning[4].target[1] = 4.0f;
            PathPlanning[4].target[0] = -4.0f;
        }
    case 6:
        {
            PathPlanning[5].target[1] = 12.5f;
            PathPlanning[5].target[0] = 5.25f;
        }
    case 7:
        {
            PathPlanning[6].target[1] = 12.09459f;
            PathPlanning[6].target[0] = 2.34459f;
        }
    case 8:
        {
            PathPlanning[7].target[1] = 9.25f;
            PathPlanning[7].target[0] = 4.0f;
        }
    case 9:
        {
            PathPlanning[8].target[1] = 1.0f;
            PathPlanning[8].target[0] = 1.0f;
        }
    }
}

/*******************************全场篮筐位置************************************/

/*******************************全场篮筐位置************************************/
void PathPlanning_all_Init(void)
{
    switch(car_order.car_point)
    {
    case 0:
    case 1:
        {
            PathPlanning[0].target[1] = 10.0f;
            PathPlanning[0].target[0] = 1.75f;

        }
    case 2:
        {
            PathPlanning[1].target[1] = 10.0f;
            PathPlanning[1].target[0] = 4.0f;

        }
    case 3:
        {
            PathPlanning[2].target[1] = 10.0f;
            PathPlanning[2].target[0] = 1.93918f;

        }
    case 4:
        {
            PathPlanning[3].target[1] = 8.75f;
            PathPlanning[3].target[0] = 4.0f;

        }
    case 5:
        {
            PathPlanning[4].target[1] = 12.5f;
            PathPlanning[4].target[0] = 2.75f;
        }
    case 6:
        {
            PathPlanning[5].target[1] = 12.5f;
            PathPlanning[5].target[0] = 5.25f;
        }
    case 7:
        {
            PathPlanning[6].target[1] = 12.09459f;
            PathPlanning[6].target[0] = 2.34459f;
        }
    case 8:
        {
            PathPlanning[7].target[1] = 9.25f;
            PathPlanning[7].target[0] = 4.0f;
        }
    case 9:
        {
            PathPlanning[8].target[1] = 1.0f;
            PathPlanning[8].target[0] = 1.0f;
        }
    }
}

/*******************************全场篮筐位置************************************/

/*******************************测试全场篮筐位置************************************/
void PathPlanning_try_Init(void)
{
    switch(car_order.car_point)
    {
    case 0:
    case 1:
        {
            PathPlanning[0].target[1] = 0.0f;
            PathPlanning[0].target[0] = 0.0f;

        }
    case 2:
        {
            PathPlanning[1].target[1] = 12.5f;
            PathPlanning[1].target[0] = 4.0f;

        }
    case 3:
        {
            PathPlanning[2].target[1] = 12.5-0.361;
            PathPlanning[2].target[0] = 4.0f;

        }
    case 4:
        {
            PathPlanning[3].target[1] = 12.5-0.361-0.361;
            PathPlanning[3].target[0] = 4.0f;

        }
    case 5:
        {
            PathPlanning[4].target[1] = 12.5-0.361-0.361-0.361;
            PathPlanning[4].target[0] = 4.0f;
        }
    case 6:
        {
            PathPlanning[5].target[1] = 12.5-0.361-0.361-0.361-0.361;
            PathPlanning[5].target[0] = 4.0f;
        }
    case 7:
        {
            PathPlanning[6].target[1] = 12.5-0.361-0.361-0.361-0.361-0.361;
            PathPlanning[6].target[0] = 4.0f;
        }
    case 8:
        {
            PathPlanning[7].target[1] = 12.5-0.361-0.361-0.361-0.361-0.361-0.361;
            PathPlanning[7].target[0] = 4.0f;
        }
    case 9:
        {
            PathPlanning[8].target[1] = 12.5-0.361-0.361-0.361-0.361-0.361-0.361-0.361;
            PathPlanning[8].target[0] = 4.0f;
        }
    }
}

/*******************************测试全场篮筐位置************************************/

void Pathplanning_get(path_planning *point)
{
    float dx, dy;

    dx = point->target[0]-usart_st.now_x;
    dy = point->target[1]-usart_st.now_y;

    // dx = point->target[0]-carrun.car_now_x;
    // dy = point->target[1]-carrun.car_now_y;

    // Error_x= pathplanning->target[0] - pathplanning->coordinate[0];
    // Error_y= pathplanning->target[1] - pathplanning->coordinate[1];

    // 使用atan2计算角度（弧度）
    float angleRadians = atan2(dy, dx);

    //point->target_angle = atan2(target_angle_y-usart_st.now_y, target_angle_x-usart_st.now_x);
    // 转换为度数
    point->angleDegrees = (angleRadians * (180.0 / M_PI))-(usart_st.now_yaw-90);

    point->distance = sqrt(dx * dx + dy * dy);
    //DMA_Printf(USART1,"%f,%f,%f,%f,%f\r\n",point->angleDegrees,point->distance,point->target[0],usart_st.now_x,usart_st.now_y);

}

//对准篮筐
float angle_get(void)
{
  return  (atan2(target_angle_y-usart_st.now_y, target_angle_x-usart_st.now_x))* (180.0 / M_PI);
  // return  (atan2(target_all_y-usart_st.now_y, target_all_x-usart_st.now_x))* (180.0 / M_PI);
}

float angle_all_get(void)
{
    return  (atan2(target_all_y-usart_st.now_y, target_all_x-usart_st.now_x))* (180.0 / M_PI);
    // return  (atan2(target_all_y-usart_st.now_y, target_all_x-usart_st.now_x))* (180.0 / M_PI);
}


float distance_get(void)
{
    return dt35_get_distance_m();
}

float angle_back_get(void) {
    float angle = ((atan2(target_angle_y-usart_st.now_y, target_angle_x-usart_st.now_x))* (180.0 / M_PI))+180;
    if(angle>=360) {
        angle = angle-360;
    }
    return angle;
}


float pian_angle_get(void) {
    float angle ;
    if ((usart_st.now_yaw-90.0)>0.0) {
        angle = car_order.car_angle-fabsf(usart_st.now_yaw-90);
    }else {
        angle = car_order.car_angle+fabsf(usart_st.now_yaw-90);
    }
    return angle;

}





