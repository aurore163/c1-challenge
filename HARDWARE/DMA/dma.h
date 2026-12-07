#ifndef __DMA_H
#define __DMA_H

#include "at32f403a_407.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

//���� ��� RTOS��ֲ/*RTOS�������������΢����
//����stm32F407�����ֲ�P205-206ͨ��ӳ���д/*


//ʹ��EN/*      1Ϊʹ��,0Ϊδʹ��
#define USART1_DMA_EN 1
#define USART2_DMA_EN 1
#define USART3_DMA_EN 1
#define UART4_DMA_EN 	1
#define UART5_DMA_EN 	1
#define USART6_DMA_EN 1
#define USART7_DMA_EN 1
//Send DATA/*
#define SENDBUFF_SIZE  256
#define SENDBUFF2_SIZE 66
#define SENDBUFF3_SIZE 66
#define SENDBUFF4_SIZE 66
#define SENDBUFF5_SIZE 66
#define SENDBUFF6_SIZE 66
#define SENDBUFF7_SIZE 66
//Re DATA/*//�ο�����,����ʵ������޸ģ���ѭ�������У���СӦ��Ϊ����ָ���С�Ĺ�����������ָ�뷴��Ѱַʧ��/*
#define REBUFF_SIZE   300      
#define REBUFF2_SIZE 	280   //5�����ݵĳ���
#define REBUFF3_SIZE 	160   //ʮ�����ݵĳ���
#define REBUFF4_SIZE  160
#define REBUFF5_SIZE 	300
#define REBUFF6_SIZE 	300
#define REBUFF7_SIZE 	300

//�������ݻ����� /*
extern uint8_t SendBuff[SENDBUFF_SIZE];
extern uint8_t SendBuff2[SENDBUFF2_SIZE];
extern uint8_t SendBuff3[SENDBUFF3_SIZE];
extern uint8_t SendBuff4[SENDBUFF4_SIZE];
extern uint8_t SendBuff5[SENDBUFF5_SIZE];
extern uint8_t SendBuff6[SENDBUFF6_SIZE];
extern uint8_t SendBuff7[SENDBUFF7_SIZE];

extern uint8_t ReBuff[REBUFF_SIZE];
extern uint8_t ReBuff2[REBUFF2_SIZE];
extern uint8_t ReBuff3[REBUFF3_SIZE];
extern uint8_t ReBuff4[REBUFF4_SIZE];
extern uint8_t ReBuff5[REBUFF5_SIZE];
extern uint8_t ReBuff6[REBUFF6_SIZE];
extern uint8_t ReBuff7[REBUFF7_SIZE];

extern uint8_t usart_data[REBUFF_SIZE];
extern uint8_t usart_data2[REBUFF2_SIZE];
extern uint8_t usart_data3[REBUFF3_SIZE];
extern uint8_t usart_data4[REBUFF4_SIZE];
extern uint8_t usart_data5[REBUFF5_SIZE];
extern uint8_t usart_data6[REBUFF6_SIZE];
extern uint8_t usart_data7[REBUFF7_SIZE];

volatile extern uint8_t* usart1_end;
volatile extern uint8_t* usart2_end;
volatile extern uint8_t* usart3_end;
volatile extern uint8_t* usart4_end;
volatile extern uint8_t* usart5_end;
volatile extern uint8_t* usart6_end;
volatile extern uint8_t* usart7_end;
extern volatile uint32_t uart3_rx_frame_cnt;
extern volatile uint32_t uart5_rx_frame_cnt;
extern volatile uint32_t uart7_rx_frame_cnt;

//Ӧ�ú���/*DMA
void DMA_Printf(usart_type* USARTx,const char *format,...);//printf dma ����/*

void USART_DATA_DMA(usart_type* USARTx);//����DMA�����ж�/*
void USART_DATA(usart_type* USARTx);//���ڽ������ݴ���/*


//���ն�ΪDMA2��		���Ͷ�ΪDMA1

//��ʼ������/*DMA
void USART1_TX_RX_DMA_Init(void);
void USART2_TX_RX_DMA_Init(void);
void USART3_TX_RX_DMA_Init(void);
void USART4_TX_RX_DMA_Init(void);
void USART5_TX_RX_DMA_Init(void);
void USART6_TX_RX_DMA_Init(void);
void USART7_TX_RX_DMA_Init(void);

void USART_TXRX_DMA_Init(void);  //USART DMA ��ʼ��/* �ܵĵ��ú������궨��ȷ��ʹ��

//���ܺ���/*DMA
void USART1_Transmit_DMA(uint16_t size); //USART1 DMA ����/*
void USART2_Transmit_DMA(uint16_t size);
void USART3_Transmit_DMA(uint16_t size);
void USART3_RX_DMA_Recover(void);
void USART4_Transmit_DMA(uint16_t size);
void USART5_Transmit_DMA(uint16_t size);
void USART6_Transmit_DMA(uint16_t size);
void USART7_Transmit_DMA(uint16_t size);

static void USART1_Receive_DMA(void);//USART1 DMA ����/*
static void USART2_Receive_DMA(void );//USART2 DMA ����/*
static void USART3_Receive_DMA(void );//USART3 DMA ����/*
static void USART4_Receive_DMA(void );//USART4 DMA ����/* 
static void USART5_Receive_DMA(void);
static void USART6_Receive_DMA(void);
static void USART7_Receive_DMA(void);

static void My_memset(void *Buff,int len);



#endif





