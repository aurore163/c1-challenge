#include "main.h"
#include "chassis_app.h"

/* ================= 全局速度变量（原 main.c 第 2-4 行）================= */
float setspeed1;
float setspeed2;
float setspeed3;

/* ================= 任务配置（原 main.c 第 13-57 行）================= */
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
		ChassisApp_RemoteInputUpdate();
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
		remote_valid = ChassisApp_RemoteVelocityGet(&remote_velocity);

		if((remote_valid != 0U) &&
		   (ChassisApp_VelocityHasEffectiveCmd(&remote_velocity, cmd_hold_deadband_mps, cmd_w_deadband_rad_s) != 0U))
		{
			remote_effective = 1U;
		}

		if(remote_effective == 0U)
		{
			if(ChassisApp_OpenLoopApply(&target_velocity, rc_sc_flag, 0U, chassis_control_dt_s) != 0U)
			{
				cmd_active = 1U;
				raw_cmd_vx = target_velocity.Vx;
				raw_cmd_vy = target_velocity.Vy;
				raw_cmd_vw = target_velocity.Vw;
			}
		}

		else if(remote_effective != 0U)
		{
			(void)ChassisApp_OpenLoopApply(&target_velocity, rc_sc_flag, 1U, chassis_control_dt_s);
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

		Robotcar.Wheel_Angle[0] = ChassisApp_NormalizeAngle360f(CHASSIS_START_WHEEL_ANGLE_0 + Robotcar.Wheel_Angle[0]);
		Robotcar.Wheel_Angle[1] = ChassisApp_NormalizeAngle360f(CHASSIS_START_WHEEL_ANGLE_1 + Robotcar.Wheel_Angle[1]);
		Robotcar.Wheel_Angle[2] = ChassisApp_NormalizeAngle360f(CHASSIS_START_WHEEL_ANGLE_2 + Robotcar.Wheel_Angle[2]);
		Robotcar.Wheel_Angle[3] = ChassisApp_NormalizeAngle360f(CHASSIS_START_WHEEL_ANGLE_3 + Robotcar.Wheel_Angle[3]);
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






