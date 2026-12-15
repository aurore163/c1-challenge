#include "chassis_app.h"

/* ================= 底盘全局对象（原 main.c 第 64 行）================= */
Wheel_Data Robotcar;

/* ================= 遥控输入缓存与状态（原 main.c 第 184-186 行）=================
 * g_remote_uart5_input 仅本文件使用，保持 static；
 * rc_sc_flag / g_chassis_enable 需被 main.c 读取，去掉 static 并以
 * volatile 形式在 chassis_app.h 中 extern。 */
static RemoteUart5Input g_remote_uart5_input = {0};
volatile uint8_t rc_sc_flag = 0;
volatile uint8_t g_chassis_enable = 0;

/* ================= 开环路径点位表（原 main.c 第 259-370 行）================= */
static const OpenLoopPathTarget g_open_loop_path_targets[] = {
	{BLUE_OPEN_LOOP_STATE_ONE,
	 1U,
	 {BLUE_OPEN_LOOP_POINT1_TARGET_X_M, 0.0f},
	 {BLUE_OPEN_LOOP_POINT1_TARGET_Y_M, 0.0f},
	 BLUE_OPEN_LOOP_POINT1_TARGET_YAW_RAD,
	 BLUE_OPEN_LOOP_POINT1_DONE_DISTANCE_M,
	 BLUE_OPEN_LOOP_POINT1_DONE_YAW_RAD,
	 BLUE_OPEN_LOOP_POINT1_MAX_SPEED_MPS,
	 BLUE_OPEN_LOOP_POINT1_MIN_SPEED_MPS,
	 BLUE_OPEN_LOOP_POINT1_SPEED_KP,
	 BLUE_OPEN_LOOP_POINT1_MAX_YAW_RAD_S,
	 BLUE_OPEN_LOOP_POINT1_MIN_YAW_RAD_S,
	 BLUE_OPEN_LOOP_POINT1_YAW_KP},
	{BLUE_OPEN_LOOP_STATE_TWO,
	 10U,
	 {BLUE_OPEN_LOOP_POINT2_SEGMENT1_TARGET_X_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT2_TARGET_X_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT3_TARGET_X_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT4_TARGET_X_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT5_TARGET_X_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT6_TARGET_X_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT7_TARGET_X_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT8_TARGET_X_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT9_TARGET_X_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT10_TARGET_X_M},
	 {BLUE_OPEN_LOOP_POINT2_SEGMENT1_TARGET_Y_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT2_TARGET_Y_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT3_TARGET_Y_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT4_TARGET_Y_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT5_TARGET_Y_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT6_TARGET_Y_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT7_TARGET_Y_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT8_TARGET_Y_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT9_TARGET_Y_M,
	  BLUE_OPEN_LOOP_POINT2_SEGMENT10_TARGET_Y_M},
	 BLUE_OPEN_LOOP_POINT2_TARGET_YAW_RAD,
	 BLUE_OPEN_LOOP_POINT2_DONE_DISTANCE_M,
	 BLUE_OPEN_LOOP_POINT2_DONE_YAW_RAD,
	 BLUE_OPEN_LOOP_POINT2_MAX_SPEED_MPS,
	 BLUE_OPEN_LOOP_POINT2_MIN_SPEED_MPS,
	 BLUE_OPEN_LOOP_POINT2_SPEED_KP,
	 BLUE_OPEN_LOOP_POINT2_MAX_YAW_RAD_S,
	 BLUE_OPEN_LOOP_POINT2_MIN_YAW_RAD_S,
	 BLUE_OPEN_LOOP_POINT2_YAW_KP},
	{RED_OPEN_LOOP_STATE_ONE,
	 1U,
	 {RED_OPEN_LOOP_POINT1_TARGET_X_M, 0.0f},
	 {RED_OPEN_LOOP_POINT1_TARGET_Y_M, 0.0f},
	 RED_OPEN_LOOP_POINT1_TARGET_YAW_RAD,
	 RED_OPEN_LOOP_POINT1_DONE_DISTANCE_M,
	 RED_OPEN_LOOP_POINT1_DONE_YAW_RAD,
	 RED_OPEN_LOOP_POINT1_MAX_SPEED_MPS,
	 RED_OPEN_LOOP_POINT1_MIN_SPEED_MPS,
	 RED_OPEN_LOOP_POINT1_SPEED_KP,
	 RED_OPEN_LOOP_POINT1_MAX_YAW_RAD_S,
	 RED_OPEN_LOOP_POINT1_MIN_YAW_RAD_S,
	 RED_OPEN_LOOP_POINT1_YAW_KP},
	{RED_OPEN_LOOP_STATE_TWO,
	 20U,
	 {RED_OPEN_LOOP_POINT2_SEGMENT1_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT2_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT3_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT4_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT5_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT6_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT7_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT8_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT9_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT10_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT11_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT12_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT13_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT14_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT15_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT16_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT17_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT18_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT19_TARGET_X_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT20_TARGET_X_M},
	 {RED_OPEN_LOOP_POINT2_SEGMENT1_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT2_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT3_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT4_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT5_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT6_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT7_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT8_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT9_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT10_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT11_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT12_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT13_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT14_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT15_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT16_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT17_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT18_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT19_TARGET_Y_M,
	  RED_OPEN_LOOP_POINT2_SEGMENT20_TARGET_Y_M},
	 RED_OPEN_LOOP_POINT2_TARGET_YAW_RAD,
	 RED_OPEN_LOOP_POINT2_DONE_DISTANCE_M,
	 RED_OPEN_LOOP_POINT2_DONE_YAW_RAD,
	 RED_OPEN_LOOP_POINT2_MAX_SPEED_MPS,
	 RED_OPEN_LOOP_POINT2_MIN_SPEED_MPS,
	 RED_OPEN_LOOP_POINT2_SPEED_KP,
	 RED_OPEN_LOOP_POINT2_MAX_YAW_RAD_S,
	 RED_OPEN_LOOP_POINT2_MIN_YAW_RAD_S,
	 RED_OPEN_LOOP_POINT2_YAW_KP},
};
#define OPEN_LOOP_PATH_TARGET_COUNT (sizeof(g_open_loop_path_targets) / sizeof(g_open_loop_path_targets[0]))
#define OPEN_LOOP_PATH_NO_ACTIVE 0xFFU

/* ================= 遥控轴校准静态量（原 main.c 第 371-379 行）================= */
static float g_remote_axis_center[4] = {
	REMOTE_AXIS_CENTER_DEFAULT,
	REMOTE_AXIS_CENTER_DEFAULT,
	REMOTE_AXIS_CENTER_DEFAULT,
	REMOTE_AXIS_CENTER_DEFAULT
};
static float g_remote_axis_center_sum[4] = {0.0f, 0.0f, 0.0f, 0.0f};
static uint16_t g_remote_axis_center_sample_cnt = 0U;
static uint8_t g_remote_axis_center_ready = 0U;

/* ================= 内部函数原型（原 main.c 第 396-412 行）================= */
static float clampf_value(float value, float min_value, float max_value);
float ChassisApp_NormalizeAngle360f(float angle_deg);
static void debug_print_uart3_packed_remote_data(const ChassisReceiveDataTypedef* data);
static void debug_print_uart3_remote_payload(const uint8_t* payload);
uint8_t ChassisApp_VelocityHasEffectiveCmd(const Velocity* velocity,
                                          float linear_deadband_mps,
                                          float yaw_deadband_rad_s);
uint8_t ChassisApp_OpenLoopApply(Velocity* velocity,
                                      uint8_t flag_button_state,
                                      uint8_t cancel_request,
                                      float dt_s);
static void open_loop_runtime_start_segment(OpenLoopPathRuntime* runtime,
                                            const OpenLoopPathTarget* target);
static uint8_t apply_open_loop_path(Velocity* velocity,
                                    uint8_t flag_button_state,
                                    uint8_t cancel_request,
                                    float dt_s);

/* ============================================================================
 *                            函数实现（原 main.c 第 414-1085 行）
 * ========================================================================== */
static void remote_axis_center_try_calibrate(const RemoteUart5Input* input)
{
	uint8_t i;

	if(input == NULL)
	{
		return;
	}

	if(g_remote_axis_center_ready != 0U)
	{
		return;
	}


	for(i = 0; i < 4U; i++)
	{
		float raw = clampf_value((float)input->joystick_value[i], REMOTE_AXIS_MIN, REMOTE_AXIS_MAX);
		if(fabsf(raw - REMOTE_AXIS_CENTER_DEFAULT) > REMOTE_AXIS_CENTER_CALIB_ACCEPT_DELTA_RAW)
		{
			return;
		}
	}

	for(i = 0; i < 4U; i++)
	{
		g_remote_axis_center_sum[i] += clampf_value((float)input->joystick_value[i], REMOTE_AXIS_MIN, REMOTE_AXIS_MAX);
	}

	g_remote_axis_center_sample_cnt++;
	if(g_remote_axis_center_sample_cnt >= REMOTE_AXIS_CENTER_CALIB_FRAMES)
	{
		for(i = 0; i < 4U; i++)
		{
			g_remote_axis_center[i] = g_remote_axis_center_sum[i] / (float)g_remote_axis_center_sample_cnt;
		}
		g_remote_axis_center_ready = 1U;
	}
}

uint8_t ChassisApp_OpenLoopApply(Velocity* velocity,
                                      uint8_t flag_button_state,
                                      uint8_t cancel_request,
                                      float dt_s)
{
	return apply_open_loop_path(velocity, flag_button_state, cancel_request, dt_s);
}

static void open_loop_runtime_start_segment(OpenLoopPathRuntime* runtime,
                                            const OpenLoopPathTarget* target)
{
	float path_length_m;
	uint8_t segment_index;

	if((runtime == NULL) || (target == NULL))
	{
		return;
	}

	segment_index = runtime->segment_index;
	if(segment_index >= target->segment_count)
	{
		runtime->remaining_m = 0.0f;
		runtime->dir_x = 0.0f;
		runtime->dir_y = 0.0f;
		return;
	}

	path_length_m = sqrtf((target->segment_x_m[segment_index] * target->segment_x_m[segment_index]) +
	                      (target->segment_y_m[segment_index] * target->segment_y_m[segment_index]));
	runtime->remaining_m = path_length_m;
	if(path_length_m > target->done_distance_m)
	{
		runtime->dir_x = target->segment_x_m[segment_index] / path_length_m;
		runtime->dir_y = target->segment_y_m[segment_index] / path_length_m;
	}
	else
	{
		runtime->dir_x = 0.0f;
		runtime->dir_y = 0.0f;
	}
}

static uint8_t apply_open_loop_path(Velocity* velocity,
                                    uint8_t flag_button_state,
                                    uint8_t cancel_request,
                                    float dt_s)
{
	static uint8_t last_request_state = 0U;
	static uint8_t state_initialized = 0U;
	static uint8_t active_target_index = OPEN_LOOP_PATH_NO_ACTIVE;
	static OpenLoopPathRuntime path_runtime[OPEN_LOOP_PATH_TARGET_COUNT] = {0};
	const OpenLoopPathTarget* target = NULL;
	const OpenLoopPathTarget* active_target = NULL;
	OpenLoopPathRuntime* runtime = NULL;
	OpenLoopPathRuntime* active_runtime = NULL;
	uint8_t target_count = (uint8_t)OPEN_LOOP_PATH_TARGET_COUNT;
	uint8_t target_index = OPEN_LOOP_PATH_NO_ACTIVE;
	uint8_t i;
	float speed_cmd;
	
	float yaw_speed_cmd;
	float step_distance;
	float step_yaw;

	if(velocity == NULL)
	{
		return 0U;
	}

	for(i = 0U; i < target_count; i++)
	{
		if(flag_button_state == g_open_loop_path_targets[i].state)
		{
			target = &g_open_loop_path_targets[i];
			target_index = i;
			runtime = &path_runtime[i];
			break;
		}
	}

	if(state_initialized == 0U)
	{
		last_request_state = flag_button_state;
		state_initialized = 1U;
		if(runtime != NULL)
		{
			runtime->done_latched = 1U;
		}
	}

	velocity->Vx = 0.0f;
	velocity->Vy = 0.0f;
	velocity->Vw = 0.0f;

	if(cancel_request != 0U)
	{
		last_request_state = flag_button_state;
		if(active_target_index < target_count)
		{
			path_runtime[active_target_index].active = 0U;
			path_runtime[active_target_index].just_started = 0U;
			path_runtime[active_target_index].segment_index = 0U;
			path_runtime[active_target_index].remaining_m = 0.0f;
			path_runtime[active_target_index].dir_x = 0.0f;
			path_runtime[active_target_index].dir_y = 0.0f;
			path_runtime[active_target_index].yaw_remaining_rad = 0.0f;
			path_runtime[active_target_index].yaw_dir = 0.0f;
		}
		active_target_index = OPEN_LOOP_PATH_NO_ACTIVE;
		if(runtime != NULL)
		{
			runtime->done_latched = 1U;
		}
		return 0U;
	}

	if(target == NULL)
	{
		last_request_state = 0U;
		if(active_target_index >= target_count)
		{
			for(i = 0U; i < target_count; i++)
			{
				path_runtime[i].active = 0U;
				path_runtime[i].done_latched = 0U;
				path_runtime[i].just_started = 0U;
				path_runtime[i].segment_index = 0U;
				path_runtime[i].remaining_m = 0.0f;
				path_runtime[i].dir_x = 0.0f;
				path_runtime[i].dir_y = 0.0f;
				path_runtime[i].yaw_remaining_rad = 0.0f;
				path_runtime[i].yaw_dir = 0.0f;
			}
		}
	}

	if(dt_s <= 0.0f)
	{
		dt_s = 0.01f;
	}

	if((target != NULL) &&
	   (last_request_state != flag_button_state) &&
	   (active_target_index >= target_count) &&
	   (runtime != NULL) &&
	   (runtime->done_latched == 0U))
	{
		runtime->segment_index = 0U;
		open_loop_runtime_start_segment(runtime, target);
		runtime->yaw_remaining_rad = fabsf(target->target_yaw_rad);
		runtime->yaw_dir = (target->target_yaw_rad >= 0.0f) ? 1.0f : -1.0f;
		if((runtime->remaining_m > target->done_distance_m) ||
		   (runtime->yaw_remaining_rad > target->done_yaw_rad))
		{
			runtime->active = 1U;
			runtime->just_started = 1U;
			active_target_index = target_index;
		}
	}
	last_request_state = flag_button_state;

	if(active_target_index >= target_count)
	{
		return 0U;
	}

	active_target = &g_open_loop_path_targets[active_target_index];
	active_runtime = &path_runtime[active_target_index];

	if(active_runtime->just_started != 0U)
	{
		active_runtime->just_started = 0U;
	}
	else
	{
		step_distance = ((Robotcar.Robot_in_self.velocity_exp.Vx * active_runtime->dir_x) +
		                 (Robotcar.Robot_in_self.velocity_exp.Vy * active_runtime->dir_y)) * dt_s;
		if(step_distance < 0.0f)
		{
			
			step_distance = 0.0f;
		}
		if(step_distance >= active_runtime->remaining_m)
		{
			active_runtime->remaining_m = 0.0f;
		}
		else
		{
			active_runtime->remaining_m -= step_distance;
		}

		step_yaw = Robotcar.Robot_in_self.velocity_exp.Vw * active_runtime->yaw_dir * dt_s;
		if(step_yaw < 0.0f)
		{
			step_yaw = 0.0f;
		}
		if(step_yaw >= active_runtime->yaw_remaining_rad)
		{
			active_runtime->yaw_remaining_rad = 0.0f;
		}
		else
		{
			active_runtime->yaw_remaining_rad -= step_yaw;
		}
	}

	if((active_runtime->remaining_m <= active_target->done_distance_m) &&
	   ((active_runtime->segment_index + 1U) < active_target->segment_count))
	{
		active_runtime->segment_index++;
		open_loop_runtime_start_segment(active_runtime, active_target);
		active_runtime->just_started = 1U;
	}

	if((active_runtime->remaining_m <= active_target->done_distance_m) &&
	   (active_runtime->yaw_remaining_rad <= active_target->done_yaw_rad))
	{
		active_runtime->active = 0U;
		active_runtime->done_latched = 1U;
		active_runtime->just_started = 0U;
		active_runtime->segment_index = 0U;
		active_runtime->remaining_m = 0.0f;
		active_runtime->dir_x = 0.0f;
		active_runtime->dir_y = 0.0f;
		active_runtime->yaw_remaining_rad = 0.0f;
		active_runtime->yaw_dir = 0.0f;
		active_target_index = OPEN_LOOP_PATH_NO_ACTIVE;
		return 1U;
	}

	if(active_runtime->remaining_m > active_target->done_distance_m)
	{
		speed_cmd = active_runtime->remaining_m * active_target->speed_kp;
		speed_cmd = clampf_value(speed_cmd,
		                         active_target->min_speed_mps,
		                         active_target->max_speed_mps);
		if((speed_cmd * dt_s) > active_runtime->remaining_m)
		{
			speed_cmd = active_runtime->remaining_m / dt_s;
		}

		velocity->Vx = active_runtime->dir_x * speed_cmd;
		velocity->Vy = active_runtime->dir_y * speed_cmd;
	}

	if(active_runtime->yaw_remaining_rad > active_target->done_yaw_rad)
	{
		yaw_speed_cmd = active_runtime->yaw_remaining_rad * active_target->yaw_kp;
		yaw_speed_cmd = clampf_value(yaw_speed_cmd,
		                             active_target->min_yaw_rad_s,
		                             active_target->max_yaw_rad_s);
		if((yaw_speed_cmd * dt_s) > active_runtime->yaw_remaining_rad)
		{
			yaw_speed_cmd = active_runtime->yaw_remaining_rad / dt_s;
		}

		velocity->Vw = active_runtime->yaw_dir * yaw_speed_cmd;
	}

	return 1U;
}

static float clampf_value(float value, float min_value, float max_value)
{
	if(value > max_value)
	{
		return max_value;
	}
	if(value < min_value)
	{
		return min_value;
	}
	return value;
}

float ChassisApp_NormalizeAngle360f(float angle_deg)
{
    angle_deg = fmodf(angle_deg, 360.0f);
    if(angle_deg < 0.0f)
    {
        angle_deg += 360.0f;
    }
    return angle_deg;
}

static float normalize_remote_axis(uint8_t raw, float center)
{
	float clamped_raw = clampf_value((float)raw, REMOTE_AXIS_MIN, REMOTE_AXIS_MAX);
	float delta = clamped_raw - center;
	float normalized;

	if(fabsf(delta) <= REMOTE_AXIS_DEADBAND_RAW)
	{
		return 0.0f;
	}

	normalized = delta / REMOTE_AXIS_HALF_RANGE;

	return clampf_value(normalized, -1.0f, 1.0f);
}

static float remote_switch_to_speed_scale(uint8_t raw)
{
	float clamped_raw = clampf_value((float)raw, REMOTE_SWITCH_MIN, REMOTE_SWITCH_MAX);
	float scaled = clamped_raw * CHASSIS_KNOB_SPEED_COEFF;

	return clampf_value(scaled, 0.0f, 1.0f);
}

static int parse_remote_uart5_frame(const uint8_t* rx, uint16_t len, uint8_t* payload)
{
	uint16_t i;
	uint16_t last_index = 0U;
	uint8_t found = 0U;

	if((rx == NULL) || (payload == NULL))
	{
		return 0;
	}

	if(len < REMOTE_UART5_FRAME_LEN)
	{
		return 0;
	}

	for(i = 0; (i + REMOTE_UART5_FRAME_LEN) <= len; i++)
	{
		if((rx[i] == '[') && (rx[i + REMOTE_UART5_FRAME_LEN - 1U] == ']'))
		{
			last_index = i;
			found = 1U;
		}
	}

	if(found != 0U)
	{
		memcpy(payload, &rx[last_index + 1U], 5);
		return 1;
	}

	return 0;
}

static uint8_t packed_frame_markers_valid(uint8_t header, uint8_t footer)
{
	if((header == CHASSIS_FRAME_HEADER_NEW) && (footer == CHASSIS_FRAME_FOOTER_NEW))
	{
		return 1U;
	}

	return 0U;
}

static int parse_remote_packed_frame(const uint8_t* rx, uint16_t len, ChassisReceiveDataTypedef* data)
{
	uint16_t i;
	uint16_t last_index = 0U;
	uint8_t found = 0U;

	if((rx == NULL) || (data == NULL))
	{
		return 0;
	}

	if(len >= REMOTE_UART5_CHASSIS_FRAME_LEN)
	{
		for(i = 0; (i + REMOTE_UART5_CHASSIS_FRAME_LEN) <= len; i++)
		{
			if(packed_frame_markers_valid(rx[i], rx[i + REMOTE_UART5_CHASSIS_FRAME_LEN - 1U]) != 0U)
			{
				last_index = i;
				found = 1U;
			}
		}

		if(found != 0U)
		{
			data->joystick_value[0] = rx[last_index + 1U];
			data->joystick_value[1] = rx[last_index + 2U];
			data->joystick_value[2] = rx[last_index + 3U];
			data->joystick_value[3] = rx[last_index + 4U];
			data->knob_value = rx[last_index + 5U];
			data->flag = (rx[last_index + 6U] != 0U) ? 1U : 0U;
			data->open_loop_state = rx[last_index + 7U];
			data->frame_len = REMOTE_UART5_CHASSIS_FRAME_LEN;
			data->frame_offset = last_index;
			return 1;
		}
	}

	return 0;
}

static void debug_print_uart3_packed_remote_data(const ChassisReceiveDataTypedef* data)
{
#if UART3_CHASSIS_DEBUG_PRINT
	uint8_t joy0;
	uint8_t joy1;
	uint8_t joy2;
	uint8_t joy3;
	uint8_t knob;
	uint8_t rc_sc;
	uint8_t open_loop_state;

	if(data == NULL)
	{
		return;
	}

	joy0 = data->joystick_value[0];
	joy1 = data->joystick_value[1];
	joy2 = data->joystick_value[2];
	joy3 = data->joystick_value[3];
	knob = data->knob_value;
	rc_sc = data->flag;
	open_loop_state = data->open_loop_state;

	DMA_Printf(USART1,
	           "uart3 rx packed: joy=[%u,%u,%u,%u] knob=%u enable=%u open_loop=%u\r\n",
	           (unsigned int)joy0,
	           (unsigned int)joy1,
	           (unsigned int)joy2,
	           (unsigned int)joy3,
	           (unsigned int)knob,
	           (unsigned int)rc_sc,
	           (unsigned int)open_loop_state);
#else
	(void)data;
#endif
}

static void debug_print_uart3_remote_payload(const uint8_t* payload)
{
#if UART3_CHASSIS_DEBUG_PRINT
	uint8_t joy0;
	uint8_t joy1;
	uint8_t joy2;
	uint8_t joy3;
	uint8_t knob;

	if(payload == NULL)
	{
		return;
	}

	joy0 = payload[0];
	joy1 = payload[1];
	joy2 = payload[2];
	joy3 = payload[3];
	knob = payload[4];

	DMA_Printf(USART1,
	           "uart3 rx short: joy=[%u,%u,%u,%u] knob=%u\r\n",
	           (unsigned int)joy0,
	           (unsigned int)joy1,
	           (unsigned int)joy2,
	           (unsigned int)joy3,
	           (unsigned int)knob);
#else
	(void)payload;
#endif
}

uint8_t ChassisApp_VelocityHasEffectiveCmd(const Velocity* velocity,
                                          float linear_deadband_mps,
                                          float yaw_deadband_rad_s)
{
	if(velocity == NULL)
	{
		return 0U;
	}

	if(fabsf(velocity->Vx) >= linear_deadband_mps)
	{
		return 1U;
	}
	if(fabsf(velocity->Vy) >= linear_deadband_mps)
	{
		return 1U;
	}
	if(fabsf(velocity->Vw) >= yaw_deadband_rad_s)
	{
		return 1U;
	}

	return 0U;
}

void ChassisApp_RemoteInputUpdate(void)
{
	static uint32_t last_uart3_frame_cnt = 0;
	uint32_t uart3_frame_cnt_snapshot;
	uint16_t rx_len;
	uint8_t payload[5];
	ChassisReceiveDataTypedef chassis_data;
	const uint8_t* start_ptr;
	const uint8_t* end_ptr;

	uart3_frame_cnt_snapshot = uart3_rx_frame_cnt;
	if(uart3_frame_cnt_snapshot == last_uart3_frame_cnt)
	{
		return;
	}
	last_uart3_frame_cnt = uart3_frame_cnt_snapshot;

	start_ptr = usart_data3;
	end_ptr = (const uint8_t*)usart3_end;
	if(end_ptr < start_ptr)
	{
		return;
	}

	rx_len = (uint16_t)((end_ptr - start_ptr) + 1U);
	if((rx_len == 0U) || (rx_len > REBUFF3_SIZE))
	{
		return;
	}

	if(parse_remote_packed_frame(usart_data3, rx_len, &chassis_data) != 0)
	{
		taskENTER_CRITICAL();
		g_remote_uart5_input.joystick_value[0] = chassis_data.joystick_value[0];
		g_remote_uart5_input.joystick_value[1] = chassis_data.joystick_value[1];
		g_remote_uart5_input.joystick_value[2] = chassis_data.joystick_value[2];
		g_remote_uart5_input.joystick_value[3] = chassis_data.joystick_value[3];
		g_remote_uart5_input.knob_value = chassis_data.knob_value;
		g_remote_uart5_input.valid = 1U;
		g_remote_uart5_input.tick = xTaskGetTickCount();

		g_chassis_enable = (chassis_data.flag != 0U) ? 1U : 0U;
		rc_sc_flag = chassis_data.open_loop_state;
		taskEXIT_CRITICAL();

		debug_print_uart3_packed_remote_data(&chassis_data);
		return;
	}

	if(parse_remote_uart5_frame(usart_data3, rx_len, payload) == 0)
	{
		return;
	}

	taskENTER_CRITICAL();
	g_remote_uart5_input.joystick_value[0] = payload[0];
	g_remote_uart5_input.joystick_value[1] = payload[1];
	g_remote_uart5_input.joystick_value[2] = payload[2];
	g_remote_uart5_input.joystick_value[3] = payload[3];
	g_remote_uart5_input.knob_value = payload[4];
	g_remote_uart5_input.valid = 1;
	g_remote_uart5_input.tick = xTaskGetTickCount();
	g_chassis_enable = 1U;
	rc_sc_flag = 0U;
	taskEXIT_CRITICAL();

	debug_print_uart3_remote_payload(payload);
}

uint8_t ChassisApp_RemoteVelocityGet(Velocity* velocity)
{
	RemoteUart5Input local;
	TickType_t now;
	static TickType_t first_valid_tick = 0U;
	float left_x;
	float left_y;
	float right_x;
	float right_y;
	float speed_scale;
	float base_vx;
	float base_vy;
	float base_vw;

	if(velocity == NULL)
	{
		return 0;
	}

	taskENTER_CRITICAL();
	local = g_remote_uart5_input;
	taskEXIT_CRITICAL();

	if(local.valid == 0U)
	{
		first_valid_tick = 0U;
		return 0;
	}

	now = xTaskGetTickCount();
	if(first_valid_tick == 0U)
	{
		first_valid_tick = now;
	}

	remote_axis_center_try_calibrate(&local);
	if(g_remote_axis_center_ready == 0U)
	{
		if((now - first_valid_tick) >= pdMS_TO_TICKS(REMOTE_AXIS_CENTER_FORCE_READY_TIMEOUT_MS))
		{
			g_remote_axis_center_ready = 1U;






		}
		else
		{
			velocity->Vx = 0.0f;
			velocity->Vy = 0.0f;
			velocity->Vw = 0.0f;
			return 1;
		}
	}

	left_x = normalize_remote_axis(local.joystick_value[REMOTE_LEFT_X_IDX], g_remote_axis_center[REMOTE_LEFT_X_IDX]);
	left_y = normalize_remote_axis(local.joystick_value[REMOTE_LEFT_Y_IDX], g_remote_axis_center[REMOTE_LEFT_Y_IDX]);
	right_x = -normalize_remote_axis(local.joystick_value[REMOTE_RIGHT_X_IDX], g_remote_axis_center[REMOTE_RIGHT_X_IDX]);
	right_y = -normalize_remote_axis(local.joystick_value[REMOTE_RIGHT_Y_IDX], g_remote_axis_center[REMOTE_RIGHT_Y_IDX]);
	speed_scale = remote_switch_to_speed_scale(local.knob_value);
	base_vx = left_y * CHASSIS_CMD_MAX_VX_MPS;
	base_vy = left_x * CHASSIS_CMD_MAX_VY_MPS;
	base_vw = right_x * CHASSIS_CMD_MAX_VW_RAD_S;


	velocity->Vx = base_vx * speed_scale;
	velocity->Vy = base_vy * speed_scale;
	velocity->Vw = base_vw * speed_scale * 1.2f;
	(void)right_y;

	return 1;
}
