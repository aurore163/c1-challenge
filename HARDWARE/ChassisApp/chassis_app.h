#ifndef __CHASSIS_APP_H
#define __CHASSIS_APP_H

#include "main.h"
#include "chassis_app_config.h"

/* ================= 串口/开关量协议与限幅参数（原 main.c 第 198-227 行）================= */
#define REMOTE_UART5_FRAME_LEN 7U
#define REMOTE_UART5_CHASSIS_FRAME_LEN 9U
#define CHASSIS_FRAME_HEADER_NEW 0xAAU
#define CHASSIS_FRAME_FOOTER_NEW 0x55U
#define REMOTE_AXIS_MIN 0.0f
#define REMOTE_AXIS_MAX 200.0f
#define REMOTE_AXIS_CENTER_DEFAULT 100.0f
#define REMOTE_AXIS_HALF_RANGE 100.0f
#define REMOTE_AXIS_DEADBAND_RAW 12.0f
#define REMOTE_AXIS_CENTER_CALIB_FRAMES 20U
#define REMOTE_AXIS_CENTER_CALIB_ACCEPT_DELTA_RAW 35.0f
#define REMOTE_AXIS_CENTER_FORCE_READY_TIMEOUT_MS 800U
#define REMOTE_SWITCH_MIN 0.0f
#define REMOTE_SWITCH_MAX 100.0f
#define CHASSIS_CMD_MAX_VX_MPS 1.2f
#define CHASSIS_CMD_MAX_VY_MPS 1.2f
#define CHASSIS_CMD_MAX_VW_RAD_S 1.8f
#define CHASSIS_KNOB_SPEED_COEFF 0.01f

#define REMOTE_LEFT_X_IDX 0
#define REMOTE_LEFT_Y_IDX 1
#define REMOTE_RIGHT_X_IDX 2
#define REMOTE_RIGHT_Y_IDX 3

#define RED_OPEN_LOOP_STATE_ONE 0x6AU
#define RED_OPEN_LOOP_STATE_TWO 0x9AU
#define BLUE_OPEN_LOOP_STATE_ONE 0xA6U
#define BLUE_OPEN_LOOP_STATE_TWO 0xA9U

#define OPEN_LOOP_PATH_MAX_SEGMENTS 20U

/* ================= 遥控输入缓存（原 main.c 第 176-182 行）================= */
typedef struct
{
	uint8_t joystick_value[4];
	uint8_t knob_value;
	uint8_t valid;
	TickType_t tick;
} RemoteUart5Input;

/* ================= 底盘串口接收帧（原 main.c 第 188-196 行）================= */
typedef struct
{
	uint8_t joystick_value[4];
	uint8_t knob_value;
	uint8_t flag;
	uint8_t open_loop_state;
	uint8_t frame_len;
	uint16_t frame_offset;
} ChassisReceiveDataTypedef;

/* ================= 开环路径数据结构（原 main.c 第 229-257 行）================= */
typedef struct
{
	uint8_t state;
	uint8_t segment_count;
	float segment_x_m[OPEN_LOOP_PATH_MAX_SEGMENTS];
	float segment_y_m[OPEN_LOOP_PATH_MAX_SEGMENTS];
	float target_yaw_rad;
	float done_distance_m;
	float done_yaw_rad;
	float max_speed_mps;
	float min_speed_mps;
	float speed_kp;
	float max_yaw_rad_s;
	float min_yaw_rad_s;
	float yaw_kp;
} OpenLoopPathTarget;

typedef struct
{
	uint8_t active;
	uint8_t done_latched;
	uint8_t just_started;
	uint8_t segment_index;
	float remaining_m;
	float dir_x;
	float dir_y;
	float yaw_remaining_rad;
	float yaw_dir;
} OpenLoopPathRuntime;

/* ================= 对外可见的底盘状态（定义在 chassis_app.c）================= */
extern Wheel_Data Robotcar;              /* 四轮目标角度/速度 */
extern volatile uint8_t rc_sc_flag;      /* 遥控器 SC 拨杆：1 = 启用开环路径 */
extern volatile uint8_t g_chassis_enable;/* 底盘总使能：0 = 停止并锁位 */

/* ================= 对外接口 ================= */

/* 解析 UART3 收到的遥控帧，刷新 g_remote_uart5_input / rc_sc_flag / g_chassis_enable
 * （原 update_remote_input_from_uart3，由 task3 周期调用） */
void ChassisApp_RemoteInputUpdate(void);

/* 把最近一帧遥控数据换算成底盘速度指令（m/s、rad/s），无有效帧时返回 0
 * （原 apply_remote_input，由 task5 周期调用） */
uint8_t ChassisApp_RemoteVelocityGet(Velocity* velocity);

/* 开环路径主逻辑：按拨杆状态选择点位/分段路径，直接改写 velocity
 * （原 apply_remote_flag_path，内部调用静态 apply_open_loop_path） */
uint8_t ChassisApp_OpenLoopApply(Velocity* velocity,
                                 uint8_t flag_button_state,
                                 uint8_t cancel_request,
                                 float dt_s);

/* 判断速度指令是否超出死区（原 velocity_has_effective_cmd） */
uint8_t ChassisApp_VelocityHasEffectiveCmd(const Velocity* velocity,
                                           float linear_deadband_mps,
                                           float yaw_deadband_rad_s);

/* 角度归一到 [0,360)（原 normalize_angle360f） */
float ChassisApp_NormalizeAngle360f(float angle_deg);

#endif /* __CHASSIS_APP_H */
