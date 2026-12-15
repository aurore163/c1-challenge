#ifndef __MAIN_H
#define __MAIN_H

#include "at32f403a_407.h"
#include "at32f403a_407_clock.h"
#include "at32f403a_407_conf.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "stdarg.h"



#include "delay.h"
#include "usart.h"
#include "led.h"
#include "exint.h"
#include "timer.h"
#include "DJI_motor.h"
#include "can.h"
#include "pid.h"
#include "key.h"
#include "dma.h"
#include "RS485.h"
#include "VESC.h"
#include "spi.h"
#include "hostPC.h"
#include "FSMstate.h"
#include "DMPower.h"
#include "MecTest.h"
#include "math.h"
#include "maths.h"
#include "OID_AbsEncoder.h"
#include "cal.h"
#include "bluetooth.h"
#include "DMPower.h"
/* ===== 全局速度变量（原 main.c 第 2-4 行，定义在 main.c）===== */
extern float setspeed1;
extern float setspeed2;
extern float setspeed3;

#endif

