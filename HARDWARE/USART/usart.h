#ifndef __USART1_H
#define __USART1_H

#include "main.h"


void Usart_Init(usart_type* usart_x,gpio_type *txio, int txpin, gpio_type *rxio, int rxpin,int boundrate);

void USART1_Init(uint32_t baudrate);
void USART2_Init(uint32_t baudrate);
void USART3_Init(uint32_t baudrate);
void USART4_Init(uint32_t baudrate);
void USART5_Init(uint32_t baudrate);
void USART6_Init(uint32_t baudrate);
void USART7_Init(uint32_t baudrate);
void USART8_Init(uint32_t baudrate);


int USART_number(char* str);
#endif





