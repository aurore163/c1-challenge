#ifndef __FSMSTATE_H
#define __FSMSTATE_H	
#include "at32f403a_407.h"

#define action_Ready				0
#define action_UP_up 				1
#define action_patboll			2
#define action_setboll			3
#define action_receboll		  4
#define action_shoot		  	5
//夹爪高度
#define Pos_Ready				100
#define Pos_UP_up 			28000
#define Pos_patboll			8000
#define Pos_setboll			11000
#define Pos_MaxPass			20000
#define Pos_receboll		30000
#define Pos_Maxheight		30000

#define DMPos_patboll   6.25f * (-0.24f)
#define DMPos_Ready     6.25f * (-0.22f)
#define DMPos_receboll  6.25f * (0.01f)
#define DMPos_setboll   6.25f * (0.10f)

#define VESC_XiQiu  	-5000 //吸球速度
#define DM_SendReady   6.25f * (0.0f)
#define DM_SendXiQiu   6.25f * (-0.44f)//吸球角度
//#define DM_SendMAX     6.25f * (1.0f)//最大角度
// 标志位
extern int   action;



typedef enum {
	
	state_Init,				//复位
	state_Ready,
	
	state_UP_up,
	state_patboll,
	state_setboll,
	state_receboll,
	state_shoot,
//	state_stop,
	
	state_Error
	
}type_State;

typedef enum {
	/* 事件 */
	event_Init,

	event_e,
	event_b,
	event_g,
	event_d,	
	event_h,
	event_D,
	
	event_usart_pross,
	event_error
}type_Event;


/* 事件的动作 */
typedef void (* Event_Action)(type_Event *event);
typedef void (* Event_Action_Usart)(type_State CurState, type_Event *event, u8 *stateN);

/* 状态转移表定义 */
typedef struct StateTrans_Table
{
	type_State NowState;
	type_Event Event;
	Event_Action ActEvernt;
	Event_Action_Usart ActEvernt_Usart;
	type_State NextState;
}StateTrans_Table;

void Fsm_Run(type_State *CurState, type_Event *CurEvent);

void func_Init(type_Event *event);
void func_Ready(type_Event *event);
void func_UP_up(type_Event *event);
void func_patboll(type_Event *event);
void func_setboll(type_Event *event);
void func_receboll(type_Event *event);
void func_shoot(type_Event *event);

void func_usart_pross(type_State CurState, type_Event *event, u8 *stateN);

#endif
