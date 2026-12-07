#include "main.h"

/************************ 电机控制参数 ******************************/


/************************ 电机控制参数 ******************************/

// 标志位
int action = -1;



/******************* 完全复位动作 ********************/

//指令错误标志位
confirm_state error = FALSE;

void func_Init(type_Event *event)
{
	
	*event = event_usart_pross;
	DMA_Printf(UART5,"状态机初始化：\n");
}
void func_Ready(type_Event *event)
{
	MOTOR1_t.PS_targetPos = DMPos_Ready;
	
	action = action_Ready;
	*event = event_usart_pross;
	DMA_Printf(UART5,"状态机准备：\n");
}

void func_UP_up(type_Event *event)
{
	MOTOR1_t.PS_targetPos = DMPos_Ready;
	moto[4].Max_Pos_Out = 3000;
	
	action = action_UP_up;
	*event = event_usart_pross;
	DMA_Printf(UART5,"机构上升：\n");
}
void func_patboll(type_Event *event)
{

//	MOTOR1_t.PS_targetPos = DMPos_Ready;
//	moto[4].target_Angle = Pos_UP_up;
	moto[4].Max_Pos_Out = 6000;
	flag_pat = 0;
	
	action = action_patboll;
	*event = event_usart_pross;
	DMA_Printf(UART5,"拍球动作：\n");
}
void func_setboll(type_Event *event)
{
	flag_Send = NoSend;
	FriWheelSpeed_set(VESC_XiQiu);
	MOTOR2_t.PS_targetPos = DM_SendXiQiu;
	
	action = action_setboll;
	*event = event_usart_pross;
	DMA_Printf(UART5,"放球动作：\n");
}
void func_receboll(type_Event *event)
{
	moto[4].target_Angle = Pos_MaxPass;
	action = action_receboll;
	flag_receboll = NORECE;
	
	*event = event_usart_pross;
	DMA_Printf(UART5,"接球动作：\n");
}

void func_usart_pross(type_State CurState, type_Event *event, u8 *stateN)
{
		switch(CurState)
		{
			case state_Init:{
			  *event = event_Init;
				break;
			}
			case state_Ready:{
			  if(Car_Data.Car_Order=='e')			*event = event_e;
				else if(Car_Data.Car_Order=='g')	*event = event_g;
				else if(Car_Data.Car_Order=='d')	*event = event_d;
				else	error = TRUE;
				break;
			}
			case state_UP_up:{
			  if(Car_Data.Car_Order=='b')			*event = event_b;
				else if(Car_Data.Car_Order=='g')	*event = event_g;
				else if(Car_Data.Car_Order=='d')	*event = event_d;
				else	error = TRUE;
				break;
			}
			case state_setboll:{
			  if(Car_Data.Car_Order=='e')			*event = event_e;
				else if(Car_Data.Car_Order=='d')	*event = event_d;
//				else if(Car_Data.Car_Order=='h')	*event = event_h;
				else	error = TRUE;
				break;
			}
			case state_patboll:{
			  if(Car_Data.Car_Order=='e')			*event = event_e;
				else if(Car_Data.Car_Order=='g')	*event = event_g;
				else if(Car_Data.Car_Order=='D')	*event = event_D;
				else	error = TRUE;
				break;
			}
			case state_receboll:{
			  if(Car_Data.Car_Order=='g')	*event = event_g;
				else if(Car_Data.Car_Order=='b')	*event = event_b;
				else	error = TRUE;
				break;
			}
			default:
				break;
		}
}

/* 决策端 */
StateTrans_Table FSMtb_decision_1[] = {
	/*上一次动作执行完之后的状态 代表可以进行事件检测   无关项 		状态检测函数        确定状态，可以看作无关项 */
	{state_Init,							event_usart_pross,		0,		func_usart_pross,			state_Init},
	{state_Ready,							event_usart_pross,		0,		func_usart_pross,			state_Ready},
	{state_UP_up,							event_usart_pross,		0,		func_usart_pross,			state_UP_up},
	{state_patboll,						event_usart_pross,		0,		func_usart_pross,			state_patboll},
	{state_setboll,						event_usart_pross,		0,		func_usart_pross,			state_setboll},
	{state_receboll,					event_usart_pross,		0,		func_usart_pross,			state_receboll},
};

/* 动作端, Init函数只会运行一次, 因为没有任何一个状态的下一个状态是Init（状态等于动作, 事件决定状态的下一个状态） */
StateTrans_Table	FSMtb_action_1[]=
{/* 当前状态						当前事件		执行当前事件所对应的功能		无关项		下一个状态 */
	{state_Init,				event_Init,	func_Ready,					0,		state_Ready},
	
	{state_Ready,				event_e,		func_UP_up,					0,		state_UP_up},
	{state_Ready,				event_g,		func_setboll,				0,		state_setboll},
	{state_Ready,				event_d,		func_receboll,			0,		state_receboll},
	
	{state_UP_up,				event_b,		func_patboll,				0,		state_patboll},
	{state_UP_up,				event_g,		func_setboll,				0,		state_setboll},
	{state_UP_up,				event_d,		func_receboll,			0,		state_receboll},
	
	{state_patboll,			event_e,		func_UP_up,					0,		state_UP_up},
	{state_patboll,			event_g,		func_setboll,				0,		state_setboll},
	{state_patboll,			event_D,		func_Ready,					0,		state_Ready},
	
	{state_setboll,			event_e,		func_UP_up,					0,		state_UP_up},
	{state_setboll,			event_d,		func_receboll,			0,		state_receboll},
		
	{state_receboll,		event_g,		func_setboll,				0,		state_setboll},
	{state_receboll,		event_b,		func_patboll,				0,		state_patboll},
	
	{state_shoot,				event_d,		func_receboll,			0,		state_receboll},
};

	
/****************************** 状态回调实现函数 ******************************/

/* 取苗放苗, 在mytask.c里调用, 初始传入值为 state_Init, event_Init, 理论上初始化只会进行一次 */
void Fsm_Run(type_State *CurState, type_Event *CurEvent)
{
	u8 i = 0,max = sizeof(FSMtb_decision_1) / sizeof(StateTrans_Table);
	for(i=0; i<max; i++)
	{
		/* 一种动作可能会对应不同事件, 并且FSMtb_decision_1内没有成员可以满足（NowState==state_Init&&Event==event_Init）, 所以首次进入不运行 */
		if((*CurState == FSMtb_decision_1[i].NowState)&&(*CurEvent == FSMtb_decision_1[i].Event))
		{
			/* 状态转移 */
			*CurState = FSMtb_decision_1[i].NextState;
			/* 动作执行 */
			(FSMtb_decision_1[i].ActEvernt_Usart)(*CurState, CurEvent, &i);
			break;
		}
	}
	/* error默认值是DISABLE */
	if(error == FALSE)
	{
		max = sizeof(FSMtb_action_1) / sizeof(StateTrans_Table);
		
		for(i=0; i<max; i++)
		{
			/* 当i = 0时, （NowState==state_Init&&Event==event_Init）, 首次进入运行func_Init, 并将状态转化为state_Ready_1 */
			if((*CurState == FSMtb_action_1[i].NowState)&&(*CurEvent == FSMtb_action_1[i].Event))
			{
				/* 状态转移, 首次运行将mytask.c内部的CurState_1转化为state_Ready_1 */
				*CurState = FSMtb_action_1[i].NextState;
				/* 动作执行, 首次运行将mytask.c内部的CurEvent_1转化为event_usart_pross_1 */
				(FSMtb_action_1[i].ActEvernt)(CurEvent);
				break;
			}
		}
	}
	else
	{
		/* 只有当串口接收到的数据为错误数据时, error才会为TRUE */
		error = FALSE;
	}
}












