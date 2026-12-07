#ifndef __RS485_H
#define __RS485_H

#include "at32f403a_407.h"

#define USART2_TO_RS485_EN  0		//1为使能RS485 ，0为不使能
#define USART3_TO_RS485_EN  0		//1为使能RS485 ，0为不使能

void RS485_USART2_Init(uint32_t baudrate);
void RS485_USART3_Init(uint32_t baudrate);


#endif
