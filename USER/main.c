#include "main.h"
 float setspeed1;
	float setspeed2;
	float setspeed3;
#define M_PI 3.14159265358979323846f
#define DEG_TO_RAD (M_PI / 180.0f)
#define WHEEL_DIAMETER_M 0.17f
#define MOTOR_REDUCTION_RATIO (3591.0f / 187.0f)
#define WHEEL_MPS_TO_MOTOR_RPM ((60.0f * MOTOR_REDUCTION_RATIO) / (M_PI * WHEEL_DIAMETER_M))
#define CAR_SPEED_RPM_TO_MPS ((M_PI * WHEEL_DIAMETER_M) / 60.0f)
#define OPEN_LOOP_YAW_ESTIMATE_ROBOT_R_M 0.39652f

#define START_TASK_PRIO		1

#define START_STK_SIZE 		256

TaskHandle_t StartTask_Handler;

void start_task(void *pvParameters);


#define TASK1_TASK_PRIO		2

#define TASK1_STK_SIZE 		256

TaskHandle_t Task1Task_Handler;

void task1_task(void *pvParameters);


#define TASK2_TASK_PRIO		1

#define TASK2_STK_SIZE 		256

TaskHandle_t Task2Task_Handler;

void task2_task(void *pvParameters);


#define TASK3_TASK_PRIO		3

#define TASK3_STK_SIZE 		256

TaskHandle_t Task3Task_Handler;

void task3_task(void *pvParameters);


#define TASK5_TASK_PRIO		4

#define TASK5_STK_SIZE 		256

TaskHandle_t Task5Task_Handler;

void task5_task(void *pvParameters);

SemaphoreHandle_t BinarySemaphore;






Wheel_Data Robotcar;

#define BLUE_OPEN_LOOP_POINT1_TARGET_X_M 1.4837f//1.077一号点位   1.334 二号点位  小组赛1.4837
#define BLUE_OPEN_LOOP_POINT1_TARGET_Y_M -0.42f//0.23一号点位    0.26 二号点位   小组赛0.319
#define BLUE_OPEN_LOOP_POINT1_TARGET_YAW_RAD (-6.15f * DEG_TO_RAD)


#define BLUE_OPEN_LOOP_POINT1_DONE_DISTANCE_M 0.01f
#define BLUE_OPEN_LOOP_POINT1_DONE_YAW_RAD (2.0f * DEG_TO_RAD)
#define BLUE_OPEN_LOOP_POINT1_MAX_SPEED_MPS  1.0f//1.35 0.8
#define BLUE_OPEN_LOOP_POINT1_MIN_SPEED_MPS 0.01f//0.35 0.2 
#define BLUE_OPEN_LOOP_POINT1_SPEED_KP 4.60f//7.6，或许不需要这么大
#define BLUE_OPEN_LOOP_POINT1_MAX_YAW_RAD_S 0.80f
#define BLUE_OPEN_LOOP_POINT1_MIN_YAW_RAD_S 0.05f
#define BLUE_OPEN_LOOP_POINT1_YAW_KP 3.20f

#define BLUE_OPEN_LOOP_POINT2_SEGMENT1_TARGET_X_M 0.50f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT1_TARGET_Y_M -0.1f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT2_TARGET_X_M 0.000f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT2_TARGET_Y_M -0.0f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT3_TARGET_X_M 0.0f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT3_TARGET_Y_M -0.00f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT4_TARGET_X_M 0.00f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT4_TARGET_Y_M -0.00f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT5_TARGET_X_M 0.00f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT5_TARGET_Y_M -0.00f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT6_TARGET_X_M 0.000f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT6_TARGET_Y_M -0.00f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT7_TARGET_X_M 0.00f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT7_TARGET_Y_M -0.0f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT8_TARGET_X_M 0.0f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT8_TARGET_Y_M -0.000f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT9_TARGET_X_M 0.0f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT9_TARGET_Y_M -0.0f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT10_TARGET_X_M 0.0f
#define BLUE_OPEN_LOOP_POINT2_SEGMENT10_TARGET_Y_M -0.0f//0.422   

#define BLUE_OPEN_LOOP_POINT2_YAW_OPEN_LOOP_SCALE 0.8584f                                                                                                                                                                  
#define BLUE_OPEN_LOOP_POINT2_TARGET_YAW_RAD -6.0* DEG_TO_RAD //越小越往杆子偏

#define BLUE_OPEN_LOOP_POINT2_DONE_DISTANCE_M 0.01f
#define BLUE_OPEN_LOOP_POINT2_DONE_YAW_RAD (0.5f * DEG_TO_RAD)
#define BLUE_OPEN_LOOP_POINT2_MAX_SPEED_MPS 1.0f
#define BLUE_OPEN_LOOP_POINT2_MIN_SPEED_MPS 0.01f
#define BLUE_OPEN_LOOP_POINT2_SPEED_KP 4.60f   /// 4.60
#define BLUE_OPEN_LOOP_POINT2_MAX_YAW_RAD_S 1.05f
#define BLUE_OPEN_LOOP_POINT2_MIN_YAW_RAD_S 1.00f
#define BLUE_OPEN_LOOP_POINT2_YAW_KP 5.50f // 5.50 

#define RED_OPEN_LOOP_POINT1_TARGET_X_M -1.265f//1.41   //1.395前两根的杆
#define RED_OPEN_LOOP_POINT1_TARGET_Y_M -0.330f//0.250  //0.349
#define RED_OPEN_LOOP_POINT1_TARGET_YAW_RAD (3.5f * DEG_TO_RAD)//-1
#define RED_OPEN_LOOP_POINT1_DONE_DISTANCE_M 0.01f
#define RED_OPEN_LOOP_POINT1_DONE_YAW_RAD (2.0f * DEG_TO_RAD)
#define RED_OPEN_LOOP_POINT1_MAX_SPEED_MPS 1.0f//0.8
#define RED_OPEN_LOOP_POINT1_MIN_SPEED_MPS 0.01f//0.35
#define RED_OPEN_LOOP_POINT1_SPEED_KP 4.60f
#define RED_OPEN_LOOP_POINT1_MAX_YAW_RAD_S 0.80f
#define RED_OPEN_LOOP_POINT1_MIN_YAW_RAD_S 0.05f
#define RED_OPEN_LOOP_POINT1_YAW_KP 2.20f

#define RED_OPEN_LOOP_POINT2_SEGMENT1_TARGET_X_M 0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT1_TARGET_Y_M (-0.07f / 1.55f)
#define RED_OPEN_LOOP_POINT2_SEGMENT2_TARGET_X_M 0.000f																																																		
#define RED_OPEN_LOOP_POINT2_SEGMENT2_TARGET_Y_M 0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT3_TARGET_X_M (1.45f / 1.55f)
#define RED_OPEN_LOOP_POINT2_SEGMENT3_TARGET_Y_M (-0.20f / 1.55f)
#define RED_OPEN_LOOP_POINT2_SEGMENT4_TARGET_X_M 0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT4_TARGET_Y_M -0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT5_TARGET_X_M 0.00f
#define RED_OPEN_LOOP_POINT2_SEGMENT5_TARGET_Y_M 0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT6_TARGET_X_M 0.00f
#define RED_OPEN_LOOP_POINT2_SEGMENT6_TARGET_Y_M -0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT7_TARGET_X_M 0.00f
#define RED_OPEN_LOOP_POINT2_SEGMENT7_TARGET_Y_M -0.00f
#define RED_OPEN_LOOP_POINT2_SEGMENT8_TARGET_X_M 0.00f//20 * 7  * 2 = 280
#define RED_OPEN_LOOP_POINT2_SEGMENT8_TARGET_Y_M -0.00f																																													
#define RED_OPEN_LOOP_POINT2_SEGMENT9_TARGET_X_M 0.0f
#define RED_OPEN_LOOP_POINT2_SEGMENT9_TARGET_Y_M -0.00f
#define RED_OPEN_LOOP_POINT2_SEGMENT10_TARGET_X_M 0.0f
#define RED_OPEN_LOOP_POINT2_SEGMENT10_TARGET_Y_M -0.0f
#define RED_OPEN_LOOP_POINT2_SEGMENT11_TARGET_X_M 0.0f
#define RED_OPEN_LOOP_POINT2_SEGMENT11_TARGET_Y_M -0.0f
#define RED_OPEN_LOOP_POINT2_SEGMENT12_TARGET_X_M 0.00f
#define RED_OPEN_LOOP_POINT2_SEGMENT12_TARGET_Y_M -0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT13_TARGET_X_M 0.0f
#define RED_OPEN_LOOP_POINT2_SEGMENT13_TARGET_Y_M -0.00f
#define RED_OPEN_LOOP_POINT2_SEGMENT14_TARGET_X_M 0.0f												
#define RED_OPEN_LOOP_POINT2_SEGMENT14_TARGET_Y_M -0.0f
#define RED_OPEN_LOOP_POINT2_SEGMENT15_TARGET_X_M 0.0f
#define RED_OPEN_LOOP_POINT2_SEGMENT15_TARGET_Y_M -0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT16_TARGET_X_M 0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT16_TARGET_Y_M -0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT17_TARGET_X_M 0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT17_TARGET_Y_M -0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT18_TARGET_X_M 0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT18_TARGET_Y_M 0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT19_TARGET_X_M 0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT19_TARGET_Y_M -0.000f
#define RED_OPEN_LOOP_POINT2_SEGMENT20_TARGET_X_M 0.00f
#define RED_OPEN_LOOP_POINT2_SEGMENT20_TARGET_Y_M 0.000f
#define RED_OPEN_LOOP_POINT2_YAW_OPEN_LOOP_SCALE 0.8982f // 0.08782
#define RED_OPEN_LOOP_POINT2_TARGET_YAW_RAD (M_PI * RED_OPEN_LOOP_POINT2_YAW_OPEN_LOOP_SCALE)
#define RED_OPEN_LOOP_POINT2_DONE_DISTANCE_M 0.01f
#define RED_OPEN_LOOP_POINT2_DONE_YAW_RAD (0.8984f * DEG_TO_RAD)
#define RED_OPEN_LOOP_POINT2_MAX_SPEED_MPS 1.5f//0.95
#define RED_OPEN_LOOP_POINT2_MIN_SPEED_MPS 0.01f	
#define RED_OPEN_LOOP_POINT2_SPEED_KP 2.8f//2.6
#define RED_OPEN_LOOP_POINT2_MAX_YAW_RAD_S 1.5f//3.0
#define RED_OPEN_LOOP_POINT2_MIN_YAW_RAD_S 0.01f
#define RED_OPEN_LOOP_POINT2_YAW_KP 1.80f

typedef struct
{
	uint8_t joystick_value[4];
	uint8_t knob_value;
	uint8_t valid;
	TickType_t tick;
} RemoteUart5Input;

static RemoteUart5Input g_remote_uart5_input = {0};
static volatile uint8_t rc_sc_flag = 0;
static volatile uint8_t g_chassis_enable = 0;

typedef struct
{
	uint8_t joystick_value[4];
	uint8_t knob_value;
	uint8_t flag;
	uint8_t open_loop_state;
	uint8_t frame_len;
	uint16_t frame_offset;
} ChassisReceiveDataTypedef;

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
static float g_remote_axis_center[4] = {
	REMOTE_AXIS_CENTER_DEFAULT,
	REMOTE_AXIS_CENTER_DEFAULT,
	REMOTE_AXIS_CENTER_DEFAULT,
	REMOTE_AXIS_CENTER_DEFAULT
};
static float g_remote_axis_center_sum[4] = {0.0f, 0.0f, 0.0f, 0.0f};
static uint16_t g_remote_axis_center_sample_cnt = 0U;
static uint8_t g_remote_axis_center_ready = 0U;

#define CHASSIS_START_WHEEL_ANGLE_0 91.76f
#define CHASSIS_START_WHEEL_ANGLE_1 90.88f
#define CHASSIS_START_WHEEL_ANGLE_2 267.45f
#define CHASSIS_START_WHEEL_ANGLE_3 299.59f
#define CHASSIS_STEER_OFFSET_CALIBRATION_MODE 0U
#define UART3_CHASSIS_DEBUG_PRINT 0U
#define CHASSIS_WHEEL_ANGLE_PRINT_ENABLE 1U
#define CHASSIS_WHEEL_ANGLE_PRINT_PERIOD_MS 200U
#define CHASSIS_WHEEL_SPEED_PRINT_ENABLE 1U
#define CHASSIS_WHEEL_SPEED_PRINT_PERIOD_MS 200U
#define CHASSIS_WHEEL_ALIGN_SPEED_LIMIT_ENABLE 0U
#define STEER_MOTO_DEBUG_PRINT_ENABLE 1U
#define STEER_MOTO_DEBUG_PRINT_PERIOD_MS 100U
#define CHASSIS_STOP_STEER_READY_DEG 3.0f

static float clampf_value(float value, float min_value, float max_value);
static float normalize_angle360f(float angle_deg);
static void debug_print_uart3_packed_remote_data(const ChassisReceiveDataTypedef* data);
static void debug_print_uart3_remote_payload(const uint8_t* payload);
static uint8_t velocity_has_effective_cmd(const Velocity* velocity,
                                          float linear_deadband_mps,
                                          float yaw_deadband_rad_s);
static uint8_t apply_remote_flag_path(Velocity* velocity,
                                      uint8_t flag_button_state,
                                      uint8_t cancel_request,
                                      float dt_s);
static void open_loop_runtime_start_segment(OpenLoopPathRuntime* runtime,
                                            const OpenLoopPathTarget* target);
static uint8_t apply_open_loop_path(Velocity* velocity,
                                    uint8_t flag_button_state,
                                    uint8_t cancel_request,
                                    float dt_s);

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

static uint8_t apply_remote_flag_path(Velocity* velocity,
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

static float normalize_angle360f(float angle_deg)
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

static uint8_t velocity_has_effective_cmd(const Velocity* velocity,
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

static void update_remote_input_from_uart3(void)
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

static uint8_t apply_remote_input(Velocity* velocity)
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


int main(void)
{

	  nvic_priority_group_config(NVIC_PRIORITY_GROUP_4);


	  system_clock_config();

	delay_init();
   

	LED_Init(LED2);
	LED_Init(LED3);
	LED_Init(LED4);
	TIM1_Int_Init(2400,500);
	DJI_Pid_Init();


	CAN2_Init();
	CAN1_Init();


	USART1_Init(115200);
	USART2_Init(115200);
	USART3_Init(115200);
	USART4_Init(115200);
	USART5_Init(115200);
	USART6_Init(115200);
	USART7_Init(115200);
	USART8_Init(115200);


	USART_TXRX_DMA_Init();




    xTaskCreate((TaskFunction_t )start_task,
                (const char*    )"start_task",
                (uint16_t       )START_STK_SIZE,
                (void*          )NULL,
                (UBaseType_t    )START_TASK_PRIO,
                (TaskHandle_t*  )&StartTask_Handler);

    vTaskStartScheduler();
}


void start_task(void *pvParameters)
{
    taskENTER_CRITICAL();
	BaseType_t task_create_ok;


	BinarySemaphore=xSemaphoreCreateBinary();

    task_create_ok = xTaskCreate((TaskFunction_t )task1_task,
                                 (const char*    )"task1_task",
                                 (uint16_t       )TASK1_STK_SIZE,
                                 (void*          )NULL,
                                 (UBaseType_t    )TASK1_TASK_PRIO,
                                 (TaskHandle_t*  )&Task1Task_Handler);
	if(task_create_ok != pdPASS) { DMA_Printf(USART1, "create task1_task failed\r\n"); }

    task_create_ok = xTaskCreate((TaskFunction_t )task2_task,
                                 (const char*    )"task2_task",
                                 (uint16_t       )TASK2_STK_SIZE,
                                 (void*          )NULL,
                                 (UBaseType_t    )TASK2_TASK_PRIO,
                                 (TaskHandle_t*  )&Task2Task_Handler);
	if(task_create_ok != pdPASS) { DMA_Printf(USART1, "create task2_task failed\r\n"); }

    task_create_ok = xTaskCreate((TaskFunction_t )task3_task,
                                 (const char*    )"task3_task",
                                 (uint16_t       )TASK3_STK_SIZE,
                                 (void*          )NULL,
                                 (UBaseType_t    )TASK3_TASK_PRIO,
                                 (TaskHandle_t*  )&Task3Task_Handler);
	if(task_create_ok != pdPASS) { DMA_Printf(USART1, "create task3_task failed\r\n"); }

    task_create_ok = xTaskCreate((TaskFunction_t )task5_task,
                                 (const char*    )"task5_task",
                                 (uint16_t       )TASK5_STK_SIZE,
                                 (void*          )NULL,
                                 (UBaseType_t    )TASK5_TASK_PRIO,
                                 (TaskHandle_t*  )&Task5Task_Handler);
	if(task_create_ok != pdPASS) { DMA_Printf(USART1, "create task5_task failed\r\n"); }

    taskEXIT_CRITICAL();
    vTaskDelete(NULL);
}

#define ABS(x) ((x>0)? (x): (-x))


void task1_task(void *pvParameters)
{
	static type_State CurState_1;
	static type_Event CurEvent_1;
	CurState_1  = state_Init;
	CurEvent_1  = event_Init;
	while(1)
	{
		switch(action)
		{
		}
    vTaskDelay(5);
	}
}


void task2_task(void *pvParameters)
{
	while(1)
	{
		LED_TOGGLE(LED2);
		vTaskDelay(200);
		LED_TOGGLE(LED3);
		vTaskDelay(200);
		LED_TOGGLE(LED4);
    vTaskDelay(200);
		vTaskDelay(10);

	}
}
void task3_task(void *pvParameters)
{
	while(1)
	{
		update_remote_input_from_uart3();
		vTaskDelay(10);

	}
}


void task5_task(void *pvParameters)
{
	const float chassis_control_dt_s = 0.01f;
	const float cmd_filter_alpha_accel = 0.50f;
	const float cmd_filter_alpha_decel = 0.08f;
	const float cmd_filter_alpha_turn_linear_decel = 0.30f;
	const float cmd_filter_alpha_reversal = 0.88f;
	const float cmd_hold_deadband_mps = 0.04f;
	const float cmd_stop_velocity_deadband_mps = 0.03f;
	const float cmd_w_deadband_rad_s = 0.02f;
	const float cmd_stop_w_deadband_rad_s = 0.02f;
#if STEER_MOTO_DEBUG_PRINT_ENABLE
	TickType_t last_steer_moto_debug_print_tick = 0U;
#endif
	Robotcar.Wheel_Angle[0] = CHASSIS_START_WHEEL_ANGLE_0;
	Robotcar.Wheel_Angle[1] = CHASSIS_START_WHEEL_ANGLE_1;
	Robotcar.Wheel_Angle[2] = CHASSIS_START_WHEEL_ANGLE_2;
	Robotcar.Wheel_Angle[3] = CHASSIS_START_WHEEL_ANGLE_3;
	Wheel_Speed_SCurve_Reset(0.0f);
	while(1)
	{
		static uint8_t stop_hold_latched = 0U;
		Velocity target_velocity = {0.0f, 0.0f, 0.0f};
		Velocity remote_velocity = {0.0f, 0.0f, 0.0f};
		uint8_t remote_valid = 0U;
		uint8_t remote_effective = 0U;
		float raw_cmd_vx = 0.0f;
		float raw_cmd_vy = 0.0f;
		float raw_cmd_vw = 0.0f;
	 	uint8_t cmd_active = 0U;
		uint8_t stop_request = 0U;
#if STEER_MOTO_DEBUG_PRINT_ENABLE
		{
			TickType_t debug_now = xTaskGetTickCount();

			if((debug_now - last_steer_moto_debug_print_tick) >= pdMS_TO_TICKS(STEER_MOTO_DEBUG_PRINT_PERIOD_MS))
			{
				last_steer_moto_debug_print_tick = debug_now;
				DMA_Printf(UART5,"JIAO:%d %d\r\n",moto[6].NowAngle * 360 / 8192,moto[7].NowAngle*360/8192);
				DMA_Printf(UART5,"DIAN:%d %d\r\n",moto[6].Now_current,moto[7].Now_current);
				DMA_Printf(UART5,"MUBIAO:%f %f\r\n", Robotcar.Wheel_Angle[1], Robotcar.Wheel_Angle[3]);
			}
		}
#endif
		remote_valid = apply_remote_input(&remote_velocity);

		if((remote_valid != 0U) &&
		   (velocity_has_effective_cmd(&remote_velocity, cmd_hold_deadband_mps, cmd_w_deadband_rad_s) != 0U))
		{
			remote_effective = 1U;
		}

		if(remote_effective == 0U)
		{
			if(apply_remote_flag_path(&target_velocity, rc_sc_flag, 0U, chassis_control_dt_s) != 0U)
			{
				cmd_active = 1U;
				raw_cmd_vx = target_velocity.Vx;
				raw_cmd_vy = target_velocity.Vy;
				raw_cmd_vw = target_velocity.Vw;
			}
		}

		else if(remote_effective != 0U)
		{
			(void)apply_remote_flag_path(&target_velocity, rc_sc_flag, 1U, chassis_control_dt_s);
			cmd_active = 1U;
			raw_cmd_vx = remote_velocity.Vx;
			raw_cmd_vy = remote_velocity.Vy;
			raw_cmd_vw = remote_velocity.Vw;
		}


		if(cmd_active == 0U)
		{
			raw_cmd_vx = 0.0f;
			raw_cmd_vy = 0.0f;
			raw_cmd_vw = 0.0f;
		}


		if(fabsf(raw_cmd_vx) < cmd_hold_deadband_mps) { raw_cmd_vx = 0.0f; }
		if(fabsf(raw_cmd_vy) < cmd_hold_deadband_mps) { raw_cmd_vy = 0.0f; }
		if(fabsf(raw_cmd_vw) < cmd_w_deadband_rad_s) { raw_cmd_vw = 0.0f; }

		if((raw_cmd_vx == 0.0f) && (raw_cmd_vy == 0.0f) && (raw_cmd_vw == 0.0f) &&
		   (fabsf(Robotcar.Robot_in_self.velocity_exp.Vx) < cmd_stop_velocity_deadband_mps) &&
		   (fabsf(Robotcar.Robot_in_self.velocity_exp.Vy) < cmd_stop_velocity_deadband_mps) &&
		   (fabsf(Robotcar.Robot_in_self.velocity_exp.Vw) < cmd_stop_w_deadband_rad_s) 
)
		{
			stop_request = 1U;
		}


		if(g_chassis_enable == 0U)
		{
			int16_t steer_cmd_0;
			int16_t steer_cmd_1;
			int16_t steer_cmd_2;
			int16_t steer_cmd_3;
			int16_t drive_cmd_0;
			int16_t drive_cmd_1;
			int16_t drive_cmd_2;
			int16_t drive_cmd_3;

			Robotcar.Robot_in_self.velocity_exp.Vx = 0.0f;
			Robotcar.Robot_in_self.velocity_exp.Vy = 0.0f;
			Robotcar.Robot_in_self.velocity_exp.Vw = 0.0f;
			stop_hold_latched = 0U;
			Robotcar.Wheel_Angle[0] = CHASSIS_START_WHEEL_ANGLE_0;
			Robotcar.Wheel_Angle[1] = CHASSIS_START_WHEEL_ANGLE_1;
			Robotcar.Wheel_Angle[2] = CHASSIS_START_WHEEL_ANGLE_2;
			Robotcar.Wheel_Angle[3] = CHASSIS_START_WHEEL_ANGLE_3;
			Inferior_Arc(&Robotcar);

			Wheel_Speed_SCurve_Apply(&Robotcar, chassis_control_dt_s, 1);

			steer_cmd_0 = SpeedSerial_Pid(&moto[5], PosSerial_Pid(&moto[5], Robotcar.Wheel_Angle[0]));
			steer_cmd_1 = SpeedSerial_Pid(&moto[6], PosSerial_Pid(&moto[6], Robotcar.Wheel_Angle[1]));
			steer_cmd_2 = SpeedSerial_Pid(&moto[4], PosSerial_Pid(&moto[4], Robotcar.Wheel_Angle[2]));
			steer_cmd_3 = SpeedSerial_Pid(&moto[7], PosSerial_Pid(&moto[7], Robotcar.Wheel_Angle[3]));

			DJI_CanSendMsg(CAN1,0x1FF 
						,steer_cmd_2                                        
						,0
						,steer_cmd_1
						,0);
						//6020 2 3 1 4 鍙冲悗杞? 鍙冲墠杞?
			DJI_CanSendMsg(CAN2,0x1FF
						,0
						,steer_cmd_0
						,0
						,steer_cmd_3);//宸﹀墠杞? 宸﹀悗杞?

			drive_cmd_0 = SpeedSerial_Pid(&moto[1], 0);
			drive_cmd_1 = SpeedSerial_Pid(&moto[2], 0);
			drive_cmd_2 = SpeedSerial_Pid(&moto[0], 0);
			drive_cmd_3 = SpeedSerial_Pid(&moto[3], 0);

			DJI_CanSendMsg(CAN2,0x200
						,0
						,drive_cmd_0
						,0
						,drive_cmd_3);
			DJI_CanSendMsg(CAN1,0x200
						,drive_cmd_2
						,0
						,drive_cmd_1
						,0);
			vTaskDelay(10);
			continue;
		}


	if(stop_request != 0U)
	{
		int target_rpm_0;
		int target_rpm_1;
		int target_rpm_2;
		int target_rpm_3;
		int16_t steer_cmd_0;
		int16_t steer_cmd_1;
		int16_t steer_cmd_2;
		int16_t steer_cmd_3;
		int16_t drive_cmd_0;
		int16_t drive_cmd_1;
		int16_t drive_cmd_2;
		int16_t drive_cmd_3;

		Robotcar.Robot_in_self.velocity_exp.Vx = 0.0f;
		Robotcar.Robot_in_self.velocity_exp.Vy = 0.0f;
		Robotcar.Robot_in_self.velocity_exp.Vw = 0.0f;
		if(stop_hold_latched == 0U)
		{
			Robotcar.Wheel_Angle[0] = (float)moto[5].NowAngle * 360.0f / 8192.0f;
			Robotcar.Wheel_Angle[1] = (float)moto[6].NowAngle * 360.0f / 8192.0f;
			Robotcar.Wheel_Angle[2] = (float)moto[4].NowAngle * 360.0f / 8192.0f;
			Robotcar.Wheel_Angle[3] = (float)moto[7].NowAngle * 360.0f / 8192.0f;
			Robotcar.Wheel_Speed[0] = 0.0f;
			Robotcar.Wheel_Speed[1] = 0.0f;
			Robotcar.Wheel_Speed[2] = 0.0f;
			Robotcar.Wheel_Speed[3] = 0.0f;
		}
		Wheel_Speed_SCurve_Apply(&Robotcar, chassis_control_dt_s, 1);


		if(stop_hold_latched == 0U)
		{
			DJI_CanSendMsg(CAN2,0x200
					,0
					,0
					,0
					,0);
			DJI_CanSendMsg(CAN1,0x200
					,0
					,0
					,0
					,0);
			stop_hold_latched = 1U;
		}

		steer_cmd_0 = SpeedSerial_Pid(&moto[5], PosSerial_Pid(&moto[5], Robotcar.Wheel_Angle[0]));
		steer_cmd_1 = SpeedSerial_Pid(&moto[6], PosSerial_Pid(&moto[6], Robotcar.Wheel_Angle[1]));
		steer_cmd_2 = SpeedSerial_Pid(&moto[4], PosSerial_Pid(&moto[4], Robotcar.Wheel_Angle[2]));
		steer_cmd_3 = SpeedSerial_Pid(&moto[7], PosSerial_Pid(&moto[7], Robotcar.Wheel_Angle[3]));

		DJI_CanSendMsg(CAN1,0x1FF
					,steer_cmd_2
					,0
					,steer_cmd_1
					,0);
		DJI_CanSendMsg(CAN2,0x1FF
					,0
					,steer_cmd_0
					,0
					,steer_cmd_3);

		target_rpm_0 = 0;
		target_rpm_1 = 0;
		target_rpm_2 = 0;
		target_rpm_3 = 0;

		drive_cmd_0 = SpeedSerial_Pid(&moto[1], target_rpm_0);
		drive_cmd_1 = SpeedSerial_Pid(&moto[2], target_rpm_1);
		drive_cmd_2 = SpeedSerial_Pid(&moto[0], target_rpm_2);
		drive_cmd_3 = SpeedSerial_Pid(&moto[3], target_rpm_3);

		DJI_CanSendMsg(CAN2,0x200
					,0
					,drive_cmd_0
					,0
					,drive_cmd_3);
		DJI_CanSendMsg(CAN1,0x200
					,drive_cmd_2
					,0
					,drive_cmd_1
					,0);
		vTaskDelay(10);
		continue;
	}


	stop_hold_latched = 0U;

	{

		float alpha_vx = (fabsf(raw_cmd_vx) < fabsf(Robotcar.Robot_in_self.velocity_exp.Vx)) ? cmd_filter_alpha_decel : cmd_filter_alpha_accel;
		float alpha_vy = (fabsf(raw_cmd_vy) < fabsf(Robotcar.Robot_in_self.velocity_exp.Vy)) ? cmd_filter_alpha_decel : cmd_filter_alpha_accel;
		float alpha_vw = (fabsf(raw_cmd_vw) < fabsf(Robotcar.Robot_in_self.velocity_exp.Vw)) ? cmd_filter_alpha_decel : cmd_filter_alpha_accel;


		if((raw_cmd_vx * Robotcar.Robot_in_self.velocity_exp.Vx) < 0.0f) { alpha_vx = cmd_filter_alpha_reversal; }
		if((raw_cmd_vy * Robotcar.Robot_in_self.velocity_exp.Vy) < 0.0f) { alpha_vy = cmd_filter_alpha_reversal; }
		if((raw_cmd_vw * Robotcar.Robot_in_self.velocity_exp.Vw) < 0.0f) { alpha_vw = cmd_filter_alpha_reversal; }

		if((raw_cmd_vx == 0.0f) && (raw_cmd_vy == 0.0f) && (raw_cmd_vw != 0.0f))
		{
			if(alpha_vx < cmd_filter_alpha_turn_linear_decel) { alpha_vx = cmd_filter_alpha_turn_linear_decel; }
			if(alpha_vy < cmd_filter_alpha_turn_linear_decel) { alpha_vy = cmd_filter_alpha_turn_linear_decel; }
		}

		Robotcar.Robot_in_self.velocity_exp.Vx += alpha_vx * (raw_cmd_vx - Robotcar.Robot_in_self.velocity_exp.Vx);
		Robotcar.Robot_in_self.velocity_exp.Vy += alpha_vy * (raw_cmd_vy - Robotcar.Robot_in_self.velocity_exp.Vy);
		Robotcar.Robot_in_self.velocity_exp.Vw += alpha_vw * (raw_cmd_vw - Robotcar.Robot_in_self.velocity_exp.Vw);
	}

	{
		
		int16_t steer_cmd_0;
		int16_t steer_cmd_1;
		int16_t steer_cmd_2;
		int16_t steer_cmd_3;
		int16_t drive_cmd_0;
		int16_t drive_cmd_1;
		int16_t drive_cmd_2;
		int16_t drive_cmd_3;
		int target_rpm_0;
		int target_rpm_1;
		int target_rpm_2;
		int target_rpm_3;


		robot_velocity_to_rubber_position_to_wheel_speed(&Robotcar);

		Robotcar.Wheel_Angle[0] = normalize_angle360f(CHASSIS_START_WHEEL_ANGLE_0 + Robotcar.Wheel_Angle[0]);
		Robotcar.Wheel_Angle[1] = normalize_angle360f(CHASSIS_START_WHEEL_ANGLE_1 + Robotcar.Wheel_Angle[1]);
		Robotcar.Wheel_Angle[2] = normalize_angle360f(CHASSIS_START_WHEEL_ANGLE_2 + Robotcar.Wheel_Angle[2]);
		Robotcar.Wheel_Angle[3] = normalize_angle360f(CHASSIS_START_WHEEL_ANGLE_3 + Robotcar.Wheel_Angle[3]);
		Inferior_Arc(&Robotcar);

		Wheel_Speed_SCurve_Apply(&Robotcar, chassis_control_dt_s, 0);
		steer_cmd_0 = SpeedSerial_Pid(&moto[5], PosSerial_Pid(&moto[5], Robotcar.Wheel_Angle[0]));
		steer_cmd_1 = SpeedSerial_Pid(&moto[6], PosSerial_Pid(&moto[6], Robotcar.Wheel_Angle[1]));
		steer_cmd_2 = SpeedSerial_Pid(&moto[4], PosSerial_Pid(&moto[4], Robotcar.Wheel_Angle[2]));
		steer_cmd_3 = SpeedSerial_Pid(&moto[7], PosSerial_Pid(&moto[7], Robotcar.Wheel_Angle[3]));

		DJI_CanSendMsg(CAN1,0x1FF
					,steer_cmd_2
					,0
					,steer_cmd_1
					,0);//2 3 1 4
		DJI_CanSendMsg(CAN2,0x1FF
					,0
					,steer_cmd_0						
					,0
					,steer_cmd_3);

		target_rpm_0 = (int)(Robotcar.Wheel_Speed[0] * WHEEL_MPS_TO_MOTOR_RPM * 3.0f);
		target_rpm_1 = (int)(Robotcar.Wheel_Speed[1] * WHEEL_MPS_TO_MOTOR_RPM * 3.0f);
		target_rpm_2 = (int)(Robotcar.Wheel_Speed[2] * WHEEL_MPS_TO_MOTOR_RPM * 3.0f);
		target_rpm_3 = (int)(Robotcar.Wheel_Speed[3] * WHEEL_MPS_TO_MOTOR_RPM * 3.0f);                                                                                                                                                                                                                                                      

		drive_cmd_0 = SpeedSerial_Pid(&moto[1], target_rpm_0);
		drive_cmd_1 = SpeedSerial_Pid(&moto[2], target_rpm_1);
		drive_cmd_2 = SpeedSerial_Pid(&moto[0], target_rpm_2);
		drive_cmd_3 = SpeedSerial_Pid(&moto[3], target_rpm_3);

		DJI_CanSendMsg(CAN2,0x200
					,0 
					,drive_cmd_0
					,0
					,drive_cmd_3);
		DJI_CanSendMsg(CAN1,0x200
					,drive_cmd_2
					,0
					,drive_cmd_1
					,0);
	}



		vTaskDelay(10);
	}

}






