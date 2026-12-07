#include "dma.h"
#include "hostPC.h"
/**
  ******************************************************************************
  * @file    dma.c
  * @version V1.0
  * @date    2024-09-26
  * @brief   �����ж�+DMA����+���ζ��� ��غ������?
  ******************************************************************************
  * @attention 
								ֱ����ֲʱ����ע�⣺
							 1.��Ҫ���д���DMA��ʼ������	USART_TXRX_DMA_Init();
							 2.����Ҫ�Ĵ���ʹ�ܱ�־λ�Ƿ�Ϊ1���磺USART1_DMA_EN
							 3.at32û��DMA������ɱ�־λ��������������DMA��������ж����ñ�־λ��?
								 ����DMA1_Channel1_IRQHandler����usart1_tx_dma_status=0�����ٴο���ʹ��DMA_Printf����
  *
  * ����ֲ��Ƭ����stm32 F4
  * �����ߣ�DGUT����ʵ���� �� ����
  * �������Թ������� ��https://gitee.com/Tree_X_X/stm32-f4-usart_-dma_-queue.git
	* ����stm32f1x��f4x��dma_usart��ֵ
  * X_X
  ******************************************************************************
  */


//ע����������޸���������?*ע��ͬ���޸�ͷ�ļ�����չ /*�����ַ�,16����,int��ʽ����

//DMAר������
uint8_t SendBuff[SENDBUFF_SIZE] = {0};		 //USART1���ͻ�������/*
uint8_t SendBuff2[SENDBUFF2_SIZE] = {0};   //USART2���ͻ�������/*
uint8_t SendBuff3[SENDBUFF3_SIZE] = {0};   //USART2���ͻ�������/*
uint8_t SendBuff4[SENDBUFF4_SIZE] = {0};   //USART2���ͻ�������/*
uint8_t SendBuff5[SENDBUFF5_SIZE] = {0};   //USART2���ͻ�������/*
uint8_t SendBuff6[SENDBUFF6_SIZE] = {0};   //USART2���ͻ�������/*
uint8_t SendBuff7[SENDBUFF7_SIZE] = {0};   //USART2���ͻ�������/*

uint8_t ReBuff[REBUFF_SIZE] = {0};					//USART1���ջ�������/*
uint8_t ReBuff2[REBUFF2_SIZE] = {0};  		 //USART2���ջ�������/*
uint8_t ReBuff3[REBUFF3_SIZE] = {0}; 		 //USART3���ջ�������/*
uint8_t ReBuff4[REBUFF4_SIZE] = {0};					//USART1���ջ�������/*
uint8_t ReBuff5[REBUFF5_SIZE] = {0};  		 //USART2���ջ�������/*
uint8_t ReBuff6[REBUFF6_SIZE] = {0}; 		 //USART3���ջ�������/*
uint8_t ReBuff7[REBUFF7_SIZE] = {0}; 		 //USART3���ջ�������/*

//����ʹ�õĴ���1����������
uint8_t usart_data[REBUFF_SIZE];
uint8_t usart_data2[REBUFF2_SIZE];
uint8_t usart_data3[REBUFF3_SIZE];
uint8_t usart_data4[REBUFF4_SIZE];
uint8_t usart_data5[REBUFF5_SIZE];
uint8_t usart_data6[REBUFF6_SIZE];
uint8_t usart_data7[REBUFF7_SIZE];

volatile uint8_t usart1_tx_dma_status = 0;		//USART3����DMA�����־λ��? ����δ��ɣ�? �������?
volatile uint8_t usart2_tx_dma_status = 0;		//USART3����DMA�����־λ��? ����δ��ɣ�? �������?
volatile uint8_t usart3_tx_dma_status = 0;		//USART3����DMA�����־λ��? ����δ��ɣ�? �������?
volatile uint8_t usart4_tx_dma_status = 0;		//USART3����DMA�����־λ��? ����δ��ɣ�? �������?
volatile uint8_t usart5_tx_dma_status = 0;		//USART3����DMA�����־λ��? ����δ��ɣ�? �������?
volatile uint8_t usart6_tx_dma_status = 0;		//USART3����DMA�����־λ��? ����δ��ɣ�? �������?
volatile uint8_t usart7_tx_dma_status = 0;		//USART3����DMA�����־λ��? ����δ��ɣ�? �������?

//ѭ������ʹ�õĵ�ǰ����βָ��
volatile uint8_t* usart1_end = usart_data;
volatile uint8_t* usart2_end = usart_data2;
volatile uint8_t* usart3_end = usart_data3;
volatile uint8_t* usart4_end = usart_data4;
volatile uint8_t* usart5_end = usart_data5;
volatile uint8_t* usart6_end = usart_data6;
volatile uint8_t* usart7_end = usart_data7;
volatile uint32_t uart3_rx_frame_cnt = 0;
volatile uint32_t uart5_rx_frame_cnt = 0;
volatile uint32_t uart7_rx_frame_cnt = 0;

/**
  * @brief  �����ݽ��н��봦��  ��һ���ָ����Լ���Э��DIY��ֻ��ȡ���Լ���Ҫ�����ݼ���
  * @param  ѡ�� �����Ĵ�������
  * @retval ��
  */
void USART_DATA(usart_type* USARTx)
{
	int i,len;
	
    if(USARTx == USART1)
		{
			len=strlen((const char*)ReBuff);
			for(i=0;i<len;i++)usart_data[i]=ReBuff[i];//��������
			usart_data[len]='\0';
    }
    else if(USARTx == USART2)
    {
			len=strlen((const char*)ReBuff2);
			for(i=0;i<len;i++)usart_data2[i]=ReBuff2[i];//��������
			usart_data2[len]='\0';
    }
    else if(USARTx == USART3)
    {
      /* USART3 may carry binary bytes, so use DMA count instead of strlen. */
      len = REBUFF3_SIZE - dma_data_number_get(DMA2_CHANNEL3);
      if(len < 0) len = 0;
      if(len >= REBUFF3_SIZE) len = REBUFF3_SIZE - 1;
      for(i=0;i<len;i++)usart_data3[i]=ReBuff3[i];//��������
      usart_data3[len]='\0';
      if(len > 0) usart3_end = usart_data3 + len - 1;
      else usart3_end = usart_data3;
    }
		else if(USARTx == UART4)
    {
			len=strlen((const char*)ReBuff4);
			for(i=0;i<len;i++)usart_data4[i]=ReBuff4[i];//��������
			//Qt_data(usart_data4);
			usart_data4[len]='\0';
    }
		else if(USARTx == UART5)
    {
      /* UART5 may carry binary bytes, so use DMA count instead of strlen. */
      len = REBUFF5_SIZE - dma_data_number_get(DMA2_CHANNEL5);
      if(len < 0) len = 0;
      if(len >= REBUFF5_SIZE) len = REBUFF5_SIZE - 1;
			for(i=0;i<len;i++)usart_data5[i]=ReBuff5[i];//��������
			usart_data5[len]='\0';
      if(len > 0) usart5_end = usart_data5 + len - 1;
      else usart5_end = usart_data5;
    }
		else if(USARTx == USART6)
    {
			len=strlen((const char*)ReBuff6);
			for(i=0;i<len;i++)usart_data6[i]=ReBuff6[i];//��������
			Qt_data(usart_data6);
			usart_data6[len]='\0';
    }
		else if(USARTx == UART7)
    {
      /* UART7 may carry binary bytes, so use DMA count instead of strlen. */
      len = REBUFF7_SIZE - dma_data_number_get(DMA2_CHANNEL7);
      if(len < 0) len = 0;
      if(len >= REBUFF7_SIZE) len = REBUFF7_SIZE - 1;
			for(i=0;i<len;i++)usart_data7[i]=ReBuff7[i];//��������
			usart_data7[len]='\0';
      if(len > 0) usart7_end = usart_data7 + len - 1;
      else usart7_end = usart_data7;
    }
}


/**
  * @brief  USARTx TXRx DMA ��ʼ��
  * @param  ��
  * @retval ��
  */
void USART_TXRX_DMA_Init(void)
{
    #if USART1_DMA_EN
    //USART1 TXRX DMA ����/*
    USART1_TX_RX_DMA_Init();

    //USART1 DMA ����ʹ��/*
		dma_interrupt_enable(DMA1_CHANNEL1, DMA_FDT_INT, TRUE);
    //USART1 DMA ����ʹ��/*
		dma_interrupt_enable(DMA2_CHANNEL1, DMA_FDT_INT, TRUE);
    #endif

    #if USART2_DMA_EN
    //USART2 TXRX DMA ����/*
		USART2_TX_RX_DMA_Init();
    //USART2 DMA ����ʹ��/*
		dma_interrupt_enable(DMA1_CHANNEL2, DMA_FDT_INT, TRUE);
    //USART2 DMA ����ʹ��/*
		dma_interrupt_enable(DMA2_CHANNEL2, DMA_FDT_INT, TRUE);
    #endif

    #if USART3_DMA_EN
    //USART3 TXRX DMA ����/*
		USART3_TX_RX_DMA_Init();
    //USART3 DMA ����ʹ��/*
		dma_interrupt_enable(DMA1_CHANNEL3, DMA_FDT_INT, TRUE);
    //USART3 DMA ����ʹ��/*
		dma_interrupt_enable(DMA2_CHANNEL3, DMA_FDT_INT, TRUE);
    #endif
		
		#if UART4_DMA_EN
    //USART4 TXRX DMA ����/*
		USART4_TX_RX_DMA_Init();
    //USART4 DMA ����ʹ��/*
		dma_interrupt_enable(DMA1_CHANNEL4, DMA_FDT_INT, TRUE);
    //USART4 DMA ����ʹ��/*
		dma_interrupt_enable(DMA2_CHANNEL4, DMA_FDT_INT, TRUE);
    #endif
		
		#if UART5_DMA_EN
    //USART5 TXRX DMA ����/*
		USART5_TX_RX_DMA_Init();
    //USART5 DMA ����ʹ��/*
		dma_interrupt_enable(DMA1_CHANNEL5, DMA_FDT_INT, TRUE);
    //USART5 DMA ����ʹ��/*
		dma_interrupt_enable(DMA2_CHANNEL5, DMA_FDT_INT, TRUE);
    #endif
		
		#if USART6_DMA_EN
    //USART6 TXRX DMA ����/*
		USART6_TX_RX_DMA_Init();
    //USART6 DMA ����ʹ��/*
		dma_interrupt_enable(DMA1_CHANNEL6, DMA_FDT_INT, TRUE);
    //USART6 DMA ����ʹ��/*
		dma_interrupt_enable(DMA2_CHANNEL6, DMA_FDT_INT, TRUE);
    #endif
		
		#if USART7_DMA_EN
    //USART7 TXRX DMA ����/*
		USART7_TX_RX_DMA_Init();
    //USART7 DMA ����ʹ��/*
		dma_interrupt_enable(DMA1_CHANNEL7, DMA_FDT_INT, TRUE);
    //USART7 DMA ����ʹ��/*
		dma_interrupt_enable(DMA2_CHANNEL7, DMA_FDT_INT, TRUE);
    #endif
}



void USART1_TX_RX_DMA_Init(void)
{
	dma_init_type dma_init_struct;
	dma_default_para_init(&dma_init_struct);
	
	crm_periph_clock_enable(CRM_DMA1_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_DMA2_PERIPH_CLOCK, TRUE);
	
	dma_reset(DMA1_CHANNEL1);
	dma_reset(DMA2_CHANNEL1);
	
	dma_init_struct.buffer_size = SENDBUFF_SIZE;									/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_MEMORY_TO_PERIPHERAL;			/* DMA���䷽���ڴ������裩 */
	dma_init_struct.memory_data_width = DMA_MEMORY_DATA_WIDTH_BYTE;						/* �������ݵ�λ */
	dma_init_struct.peripheral_data_width = DMA_PERIPHERAL_DATA_WIDTH_BYTE;		/* �ڴ����ݵ�λ */
  dma_init_struct.memory_base_addr = (uint32_t)SendBuff;									/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&USART1->dt;		/* �������ݵ�ַ */
  dma_init_struct.memory_inc_enable = TRUE;				/* ������ڴ��ַ�Ƿ����?*/
  dma_init_struct.peripheral_inc_enable = FALSE;
	dma_init_struct.priority = DMA_PRIORITY_MEDIUM;		/* DMA����ͨ�����ȼ� */
  dma_init_struct.loop_mode_enable = FALSE;					/* ѭ��ģʽ�Ƿ��� */
  dma_init(DMA1_CHANNEL1, &dma_init_struct); 
	
  dma_init_struct.buffer_size = REBUFF_SIZE;							/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_PERIPHERAL_TO_MEMORY;		/* DMA���䷽���������ڴ棩 */
  dma_init_struct.memory_base_addr = (uint32_t)ReBuff;				/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&USART1->dt;		/* �������ݵ�ַ */
	dma_init_struct.loop_mode_enable = TRUE;					/* ѭ��ģʽ�Ƿ��� */
	dma_init(DMA2_CHANNEL1, &dma_init_struct); 
	 
	dma_interrupt_enable(DMA1_CHANNEL1, DMA_FDT_INT, TRUE);
	//dma_interrupt_enable(DMA2_CHANNEL1, DMA_FDT_INT, TRUE);
	nvic_irq_enable(DMA1_Channel1_IRQn, 2, 0);
	//nvic_irq_enable(DMA2_Channel1_IRQn, 2, 0);
	dma_flexible_config(DMA1, FLEX_CHANNEL1, DMA_FLEXIBLE_UART1_TX);
	dma_flexible_config(DMA2, FLEX_CHANNEL1, DMA_FLEXIBLE_UART1_RX);
	dma_channel_enable(DMA1_CHANNEL1, TRUE);
	dma_channel_enable(DMA2_CHANNEL1, TRUE);
}

void USART2_TX_RX_DMA_Init(void)
{
	dma_init_type dma_init_struct;
	dma_default_para_init(&dma_init_struct);
	
	crm_periph_clock_enable(CRM_DMA1_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_DMA2_PERIPH_CLOCK, TRUE);
	
	dma_reset(DMA1_CHANNEL2);
	dma_reset(DMA2_CHANNEL2);
	
	dma_init_struct.buffer_size = SENDBUFF2_SIZE;									/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_MEMORY_TO_PERIPHERAL;			/* DMA���䷽���ڴ������裩 */
	dma_init_struct.memory_data_width = DMA_MEMORY_DATA_WIDTH_BYTE;						/* �������ݵ�λ */
	dma_init_struct.peripheral_data_width = DMA_PERIPHERAL_DATA_WIDTH_BYTE;		/* �ڴ����ݵ�λ */
  dma_init_struct.memory_base_addr = (uint32_t)SendBuff2;									/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&USART2->dt;		/* �������ݵ�ַ */
  dma_init_struct.memory_inc_enable = TRUE;				/* ������ڴ��ַ�Ƿ����?*/
  dma_init_struct.peripheral_inc_enable = FALSE;
	dma_init_struct.priority = DMA_PRIORITY_MEDIUM;		/* DMA����ͨ�����ȼ� */
  dma_init_struct.loop_mode_enable = FALSE;					/* ѭ��ģʽ�Ƿ��� */
  dma_init(DMA1_CHANNEL2, &dma_init_struct); 
	
  dma_init_struct.buffer_size = REBUFF2_SIZE;							/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_PERIPHERAL_TO_MEMORY;		/* DMA���䷽���������ڴ棩 */
  dma_init_struct.memory_base_addr = (uint32_t)ReBuff2;				/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&USART2->dt;		/* �������ݵ�ַ */
	dma_init_struct.loop_mode_enable = TRUE;					/* ѭ��ģʽ�Ƿ��� */
	dma_init(DMA2_CHANNEL2, &dma_init_struct); 
	
	dma_interrupt_enable(DMA1_CHANNEL2, DMA_FDT_INT, TRUE);
//	dma_interrupt_enable(DMA2_CHANNEL2, DMA_FDT_INT, TRUE);
	nvic_irq_enable(DMA1_Channel2_IRQn, 2, 0);
//	nvic_irq_enable(DMA2_Channel2_IRQn, 2, 0);
	dma_flexible_config(DMA1, FLEX_CHANNEL2, DMA_FLEXIBLE_UART2_TX);
	dma_flexible_config(DMA2, FLEX_CHANNEL2, DMA_FLEXIBLE_UART2_RX);
	dma_channel_enable(DMA1_CHANNEL2, TRUE);
	dma_channel_enable(DMA2_CHANNEL2, TRUE);
}

void USART3_TX_RX_DMA_Init(void)
{
	dma_init_type dma_init_struct;
	dma_default_para_init(&dma_init_struct);
	
	crm_periph_clock_enable(CRM_DMA1_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_DMA2_PERIPH_CLOCK, TRUE);
	
	dma_reset(DMA1_CHANNEL3);
	dma_reset(DMA2_CHANNEL3);
	
	dma_init_struct.buffer_size = SENDBUFF3_SIZE;									/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_MEMORY_TO_PERIPHERAL;			/* DMA���䷽���ڴ������裩 */
	dma_init_struct.memory_data_width = DMA_MEMORY_DATA_WIDTH_BYTE;						/* �������ݵ�λ */
	dma_init_struct.peripheral_data_width = DMA_PERIPHERAL_DATA_WIDTH_BYTE;		/* �ڴ����ݵ�λ */
  dma_init_struct.memory_base_addr = (uint32_t)SendBuff3;									/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&USART3->dt;		/* �������ݵ�ַ */
  dma_init_struct.memory_inc_enable = TRUE;				/* ������ڴ��ַ�Ƿ����?*/
  dma_init_struct.peripheral_inc_enable = FALSE;
	dma_init_struct.priority = DMA_PRIORITY_MEDIUM;		/* DMA����ͨ�����ȼ� */
  dma_init_struct.loop_mode_enable = FALSE;					/* ѭ��ģʽ�Ƿ��� */
  dma_init(DMA1_CHANNEL3, &dma_init_struct); 
	
  dma_init_struct.buffer_size = REBUFF3_SIZE;							/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_PERIPHERAL_TO_MEMORY;		/* DMA���䷽���������ڴ棩 */
  dma_init_struct.memory_base_addr = (uint32_t)ReBuff3;				/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&USART3->dt;		/* �������ݵ�ַ */
	dma_init_struct.loop_mode_enable = TRUE;					/* ѭ��ģʽ�Ƿ��� */
	dma_init(DMA2_CHANNEL3, &dma_init_struct); 
	
	
	dma_interrupt_enable(DMA1_CHANNEL3, DMA_FDT_INT, TRUE);
	dma_interrupt_enable(DMA2_CHANNEL3, DMA_FDT_INT, TRUE);
	nvic_irq_enable(DMA1_Channel3_IRQn, 2, 0);
//	nvic_irq_enable(DMA2_Channel3_IRQn, 2, 0);
	dma_flexible_config(DMA1, FLEX_CHANNEL3, DMA_FLEXIBLE_UART3_TX);
	dma_flexible_config(DMA2, FLEX_CHANNEL3, DMA_FLEXIBLE_UART3_RX);
	dma_channel_enable(DMA1_CHANNEL3, TRUE);
	dma_channel_enable(DMA2_CHANNEL3, TRUE);
}

void USART4_TX_RX_DMA_Init(void)
{
	dma_init_type dma_init_struct;
	dma_default_para_init(&dma_init_struct);
	
	crm_periph_clock_enable(CRM_DMA1_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_DMA2_PERIPH_CLOCK, TRUE);
	
	dma_reset(DMA1_CHANNEL4);
	dma_reset(DMA2_CHANNEL4);
	
	dma_init_struct.buffer_size = SENDBUFF4_SIZE;									/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_MEMORY_TO_PERIPHERAL;			/* DMA���䷽���ڴ������裩 */
	dma_init_struct.memory_data_width = DMA_MEMORY_DATA_WIDTH_BYTE;						/* �������ݵ�λ */
	dma_init_struct.peripheral_data_width = DMA_PERIPHERAL_DATA_WIDTH_BYTE;		/* �ڴ����ݵ�λ */
  dma_init_struct.memory_base_addr = (uint32_t)SendBuff4;									/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&UART4->dt;		/* �������ݵ�ַ */
  dma_init_struct.memory_inc_enable = TRUE;				/* ������ڴ��ַ�Ƿ����?*/
  dma_init_struct.peripheral_inc_enable = FALSE;
	dma_init_struct.priority = DMA_PRIORITY_MEDIUM;		/* DMA����ͨ�����ȼ� */
  dma_init_struct.loop_mode_enable = FALSE;					/* ѭ��ģʽ�Ƿ��� */
  dma_init(DMA1_CHANNEL4, &dma_init_struct); 
	
  dma_init_struct.buffer_size = REBUFF4_SIZE;							/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_PERIPHERAL_TO_MEMORY;		/* DMA���䷽���������ڴ棩 */
  dma_init_struct.memory_base_addr = (uint32_t)ReBuff4;				/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&UART4->dt;		/* �������ݵ�ַ */
	dma_init_struct.loop_mode_enable = TRUE;					/* ѭ��ģʽ�Ƿ��� */
	dma_init(DMA2_CHANNEL4, &dma_init_struct); 
	
	
	dma_interrupt_enable(DMA1_CHANNEL4, DMA_FDT_INT, TRUE);
//	dma_interrupt_enable(DMA2_CHANNEL4, DMA_FDT_INT, TRUE);
	nvic_irq_enable(DMA1_Channel4_IRQn  , 2, 0);
//	nvic_irq_enable(DMA2_Channel4_5_IRQn, 2, 0);
	dma_flexible_config(DMA1, FLEX_CHANNEL4, DMA_FLEXIBLE_UART4_TX);
	dma_flexible_config(DMA2, FLEX_CHANNEL4, DMA_FLEXIBLE_UART4_RX);
	dma_channel_enable(DMA1_CHANNEL4, TRUE);
	dma_channel_enable(DMA2_CHANNEL4, TRUE);
}

void USART5_TX_RX_DMA_Init(void)
{
	dma_init_type dma_init_struct;
	dma_default_para_init(&dma_init_struct);
	
	crm_periph_clock_enable(CRM_DMA1_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_DMA2_PERIPH_CLOCK, TRUE);
	
	dma_reset(DMA1_CHANNEL5);
	dma_reset(DMA2_CHANNEL5);
	
	dma_init_struct.buffer_size = SENDBUFF5_SIZE;									/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_MEMORY_TO_PERIPHERAL;			/* DMA���䷽���ڴ������裩 */
	dma_init_struct.memory_data_width = DMA_MEMORY_DATA_WIDTH_BYTE;						/* �������ݵ�λ */
	dma_init_struct.peripheral_data_width = DMA_PERIPHERAL_DATA_WIDTH_BYTE;		/* �ڴ����ݵ�λ */
  dma_init_struct.memory_base_addr = (uint32_t)SendBuff5;									/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&UART5->dt;		/* �������ݵ�ַ */
  dma_init_struct.memory_inc_enable = TRUE;				/* ������ڴ��ַ�Ƿ����?*/
  dma_init_struct.peripheral_inc_enable = FALSE;
	dma_init_struct.priority = DMA_PRIORITY_MEDIUM;		/* DMA����ͨ�����ȼ� */
  dma_init_struct.loop_mode_enable = FALSE;					/* ѭ��ģʽ�Ƿ��� */
  dma_init(DMA1_CHANNEL5, &dma_init_struct); 
	
  dma_init_struct.buffer_size = REBUFF5_SIZE;							/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_PERIPHERAL_TO_MEMORY;		/* DMA���䷽���������ڴ棩 */
  dma_init_struct.memory_base_addr = (uint32_t)ReBuff5;				/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&UART5->dt;		/* �������ݵ�ַ */
	dma_init_struct.loop_mode_enable = TRUE;					/* ѭ��ģʽ�Ƿ��� */
	dma_init(DMA2_CHANNEL5, &dma_init_struct); 
	
	
	dma_interrupt_enable(DMA1_CHANNEL5, DMA_FDT_INT, TRUE);
//	dma_interrupt_enable(DMA2_CHANNEL5, DMA_FDT_INT, TRUE);
	nvic_irq_enable(DMA1_Channel5_IRQn  , 2, 0);
//	nvic_irq_enable(DMA2_Channel4_5_IRQn, 2, 0);
	dma_flexible_config(DMA1, FLEX_CHANNEL5, DMA_FLEXIBLE_UART5_TX);
	dma_flexible_config(DMA2, FLEX_CHANNEL5, DMA_FLEXIBLE_UART5_RX);
	dma_channel_enable(DMA1_CHANNEL5, TRUE);
	dma_channel_enable(DMA2_CHANNEL5, TRUE);
}


void USART6_TX_RX_DMA_Init(void)
{
	dma_init_type dma_init_struct;
	dma_default_para_init(&dma_init_struct);
	
	crm_periph_clock_enable(CRM_DMA1_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_DMA2_PERIPH_CLOCK, TRUE);
	
	dma_reset(DMA1_CHANNEL6);
	dma_reset(DMA2_CHANNEL6);
	
	dma_init_struct.buffer_size = SENDBUFF6_SIZE;									/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_MEMORY_TO_PERIPHERAL;			/* DMA���䷽���ڴ������裩 */
	dma_init_struct.memory_data_width = DMA_MEMORY_DATA_WIDTH_BYTE;						/* �������ݵ�λ */
	dma_init_struct.peripheral_data_width = DMA_PERIPHERAL_DATA_WIDTH_BYTE;		/* �ڴ����ݵ�λ */
  dma_init_struct.memory_base_addr = (uint32_t)SendBuff6;									/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&USART6->dt;		/* �������ݵ�ַ */
  dma_init_struct.memory_inc_enable = TRUE;				/* ������ڴ��ַ�Ƿ����?*/
  dma_init_struct.peripheral_inc_enable = FALSE;
	dma_init_struct.priority = DMA_PRIORITY_MEDIUM;		/* DMA����ͨ�����ȼ� */
  dma_init_struct.loop_mode_enable = FALSE;					/* ѭ��ģʽ�Ƿ��� */
  dma_init(DMA1_CHANNEL6, &dma_init_struct); 
	
  dma_init_struct.buffer_size = REBUFF6_SIZE;							/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_PERIPHERAL_TO_MEMORY;		/* DMA���䷽���������ڴ棩 */
  dma_init_struct.memory_base_addr = (uint32_t)ReBuff6;				/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&USART6->dt;		/* �������ݵ�ַ */
	dma_init_struct.loop_mode_enable = TRUE;					/* ѭ��ģʽ�Ƿ��� */
	dma_init(DMA2_CHANNEL6, &dma_init_struct); 
	
	
	dma_interrupt_enable(DMA1_CHANNEL6, DMA_FDT_INT, TRUE);
//	dma_interrupt_enable(DMA2_CHANNEL6, DMA_FDT_INT, TRUE);
	nvic_irq_enable(DMA1_Channel6_IRQn  , 2, 0);
//	nvic_irq_enable(DMA2_Channel6_7_IRQn, 2, 0);
	dma_flexible_config(DMA1, FLEX_CHANNEL6, DMA_FLEXIBLE_UART6_TX);
	dma_flexible_config(DMA2, FLEX_CHANNEL6, DMA_FLEXIBLE_UART6_RX);
	dma_channel_enable(DMA1_CHANNEL6, TRUE);
	dma_channel_enable(DMA2_CHANNEL6, TRUE);
}


void USART7_TX_RX_DMA_Init(void)
{
	dma_init_type dma_init_struct;
	dma_default_para_init(&dma_init_struct);
	
	crm_periph_clock_enable(CRM_DMA1_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_DMA2_PERIPH_CLOCK, TRUE);
	
	dma_reset(DMA1_CHANNEL7);
	dma_reset(DMA2_CHANNEL7);
	
	dma_init_struct.buffer_size = SENDBUFF7_SIZE;									/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_MEMORY_TO_PERIPHERAL;			/* DMA���䷽���ڴ������裩 */
	dma_init_struct.memory_data_width = DMA_MEMORY_DATA_WIDTH_BYTE;						/* �������ݵ�λ */
	dma_init_struct.peripheral_data_width = DMA_PERIPHERAL_DATA_WIDTH_BYTE;		/* �ڴ����ݵ�λ */
  dma_init_struct.memory_base_addr = (uint32_t)SendBuff7;									/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&UART7->dt;		/* �������ݵ�ַ */
  dma_init_struct.memory_inc_enable = TRUE;				/* ������ڴ��ַ�Ƿ����?*/
  dma_init_struct.peripheral_inc_enable = FALSE;
	dma_init_struct.priority = DMA_PRIORITY_MEDIUM;		/* DMA����ͨ�����ȼ� */
  dma_init_struct.loop_mode_enable = FALSE;					/* ѭ��ģʽ�Ƿ��� */
  dma_init(DMA1_CHANNEL7, &dma_init_struct); 
	
  dma_init_struct.buffer_size = REBUFF7_SIZE;							/* DMA�����ֽ��� */
  dma_init_struct.direction = DMA_DIR_PERIPHERAL_TO_MEMORY;		/* DMA���䷽���������ڴ棩 */
  dma_init_struct.memory_base_addr = (uint32_t)ReBuff7;				/* �ڴ����ݵ�ַ */
  dma_init_struct.peripheral_base_addr = (uint32_t)&UART7->dt;		/* �������ݵ�ַ */
	dma_init_struct.loop_mode_enable = TRUE;					/* ѭ��ģʽ�Ƿ��� */
	dma_init(DMA2_CHANNEL7, &dma_init_struct); 
	
	
	dma_interrupt_enable(DMA1_CHANNEL7, DMA_FDT_INT, TRUE);
//	dma_interrupt_enable(DMA2_CHANNEL7, DMA_FDT_INT, TRUE);
	nvic_irq_enable(DMA1_Channel7_IRQn  , 2, 0);
	dma_flexible_config(DMA1, FLEX_CHANNEL7, DMA_FLEXIBLE_UART7_TX);
	dma_flexible_config(DMA2, FLEX_CHANNEL7, DMA_FLEXIBLE_UART7_RX);
	dma_channel_enable(DMA1_CHANNEL7, TRUE);
	dma_channel_enable(DMA2_CHANNEL7, TRUE);
}



/*F4�����ֲ�P226
 *�� EN λ�á�1���������´���֮ǰ��DMA_LISR �� DMA_HISR �Ĵ��������������� ��Ӧ���¼���־��������
 */
/**
  * @brief  USARTx_DMA��������
  * @param  size�������ֽڳ���
  * @retval ��
  */
void USART1_Transmit_DMA(uint16_t size)
{
    dma_channel_enable(DMA1_CHANNEL1, FALSE); //�ȹر�ͨ��/*
    while (dma_flag_get((uint32_t)DMA1_CHANNEL1) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA1_CHANNEL1); //���DMA2_Stream7������ɱ��?
	
    dma_data_number_set(DMA1_CHANNEL1, size); //д�봫�����?*

    dma_channel_enable(DMA1_CHANNEL1, TRUE); //����ͨ��/*
	
}

void USART2_Transmit_DMA(uint16_t size)
{
    dma_channel_enable(DMA1_CHANNEL2, FALSE); //�ȹر�ͨ��/*
    while (dma_flag_get((uint32_t)DMA1_CHANNEL2) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA1_CHANNEL2); //���DMA2_Stream7������ɱ��?
	
    dma_data_number_set(DMA1_CHANNEL2, size); //д�봫�����?*

    dma_channel_enable(DMA1_CHANNEL2, TRUE); //����ͨ��/*
}

void USART3_Transmit_DMA(uint16_t size)
{
    dma_channel_enable(DMA1_CHANNEL3, FALSE); //�ȹر�ͨ��/*
    while (dma_flag_get((uint32_t)DMA1_CHANNEL3) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA1_CHANNEL3); //���DMA2_Stream7������ɱ��?
	
    dma_data_number_set(DMA1_CHANNEL3, size); //д�봫�����?*

    dma_channel_enable(DMA1_CHANNEL3, TRUE); //����ͨ��/*
}

void USART4_Transmit_DMA(uint16_t size)
{
    dma_channel_enable(DMA1_CHANNEL4, FALSE); //�ȹر�ͨ��/*
    while (dma_flag_get((uint32_t)DMA1_CHANNEL4) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA1_CHANNEL4); //���DMA2_Stream7������ɱ��?
	
    dma_data_number_set(DMA1_CHANNEL4, size); //д�봫�����?*

    dma_channel_enable(DMA1_CHANNEL4, TRUE); //����ͨ��/*
}

void USART5_Transmit_DMA(uint16_t size)
{
    dma_channel_enable(DMA1_CHANNEL5, FALSE); //�ȹر�ͨ��/*
    while (dma_flag_get((uint32_t)DMA1_CHANNEL5) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA1_CHANNEL5); //���DMA2_Stream7������ɱ��?
	
    dma_data_number_set(DMA1_CHANNEL5, size); //д�봫�����?*

    dma_channel_enable(DMA1_CHANNEL5, TRUE); //����ͨ��/*
}

void USART6_Transmit_DMA(uint16_t size)
{
    dma_channel_enable(DMA1_CHANNEL6, FALSE); //�ȹر�ͨ��/*
    while (dma_flag_get((uint32_t)DMA1_CHANNEL6) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA1_CHANNEL6); //���DMA2_Stream7������ɱ��?
	
    dma_data_number_set(DMA1_CHANNEL6, size); //д�봫�����?*

    dma_channel_enable(DMA1_CHANNEL6, TRUE); //����ͨ��/*
}
void USART7_Transmit_DMA(uint16_t size)
{
    dma_channel_enable(DMA1_CHANNEL7, FALSE); //�ȹر�ͨ��/*
    while (dma_flag_get((uint32_t)DMA1_CHANNEL7) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA1_CHANNEL7); //���DMA2_Stream7������ɱ��?
	
    dma_data_number_set(DMA1_CHANNEL7, size); //д�봫�����?*

    dma_channel_enable(DMA1_CHANNEL7, TRUE); //����ͨ��/*
}
/**
  * @brief  USART1_DMA��������
  * @param  ��
  * @retval ��
  */
static void USART1_Receive_DMA(void)
{
    dma_channel_enable(DMA2_CHANNEL1, FALSE); //�ȹر�ͨ��/*

    while (dma_flag_get((uint32_t)DMA2_CHANNEL1) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA2_CHANNEL1); //���DMA2_Stream7������ɱ��?

//    //DMA������?DMA����ʣ����?*
//    len = REBUFF_SIZE - DMA_GetCurrDataCounter (USART1_RX_DMA_Stream) ;

    dma_data_number_set(DMA2_CHANNEL1, SENDBUFF_SIZE); //д�봫�����?*

    dma_channel_enable(DMA2_CHANNEL1, TRUE); //����ͨ��/*
}

static void USART2_Receive_DMA(void)
{
    dma_channel_enable(DMA2_CHANNEL2, FALSE); //�ȹر�ͨ��/*

    while (dma_flag_get((uint32_t)DMA2_CHANNEL2) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA2_CHANNEL2); //���DMA2_Stream7������ɱ��?

//    //DMA������?DMA����ʣ����?*
//    len = REBUFF_SIZE - DMA_GetCurrDataCounter (USART1_RX_DMA_Stream) ;

    dma_data_number_set(DMA2_CHANNEL2, SENDBUFF2_SIZE); //д�봫�����?*

    dma_channel_enable(DMA2_CHANNEL2, TRUE); //����ͨ��/*
}

static void USART3_Receive_DMA(void)
{
    dma_channel_enable(DMA2_CHANNEL3, FALSE); //�ȹر�ͨ��/*

    dma_flag_clear((uint32_t)DMA2_CHANNEL3); //���DMA2_Stream7������ɱ��?

//    //DMA������?DMA����ʣ����?*
//    len = REBUFF_SIZE - DMA_GetCurrDataCounter (USART1_RX_DMA_Stream) ;

    dma_data_number_set(DMA2_CHANNEL3, REBUFF3_SIZE); //д�봫�����?*

    dma_channel_enable(DMA2_CHANNEL3, TRUE); //����ͨ��/*
}

void USART3_RX_DMA_Recover(void)
{
    usart3_end = usart_data3;
    My_memset(ReBuff3,sizeof(ReBuff3));
    USART3_Receive_DMA();
}

static void USART4_Receive_DMA(void)
{
    dma_channel_enable(DMA2_CHANNEL4, FALSE); //�ȹر�ͨ��/*

    while (dma_flag_get((uint32_t)DMA2_CHANNEL4) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA2_CHANNEL4); //���DMA2_Stream7������ɱ��?

//    //DMA������?DMA����ʣ����?*
//    len = REBUFF_SIZE - DMA_GetCurrDataCounter (USART1_RX_DMA_Stream) ;

    dma_data_number_set(DMA2_CHANNEL4, SENDBUFF4_SIZE); //д�봫�����?*

    dma_channel_enable(DMA2_CHANNEL4, TRUE); //����ͨ��/*
}

static void USART5_Receive_DMA(void)
{
    dma_channel_enable(DMA2_CHANNEL5, FALSE); //�ȹر�ͨ��/*

    while (dma_flag_get((uint32_t)DMA2_CHANNEL5) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA2_CHANNEL5); //���DMA2_Stream7������ɱ��?

//    //DMA������?DMA����ʣ����?*
//    len = REBUFF_SIZE - DMA_GetCurrDataCounter (USART1_RX_DMA_Stream) ;

    dma_data_number_set(DMA2_CHANNEL5, SENDBUFF5_SIZE); //д�봫�����?*

    dma_channel_enable(DMA2_CHANNEL5, TRUE); //����ͨ��/*
}

static void USART6_Receive_DMA(void)
{
    dma_channel_enable(DMA2_CHANNEL6, FALSE); //�ȹر�ͨ��/*

    while (dma_flag_get((uint32_t)DMA2_CHANNEL6) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA2_CHANNEL6); //���DMA2_Stream7������ɱ��?

//    //DMA������?DMA����ʣ����?*
//    len = REBUFF_SIZE - DMA_GetCurrDataCounter (USART1_RX_DMA_Stream) ;

    dma_data_number_set(DMA2_CHANNEL6, SENDBUFF6_SIZE); //д�봫�����?*

    dma_channel_enable(DMA2_CHANNEL6, TRUE); //����ͨ��/*
}
static void USART7_Receive_DMA(void)
{
    dma_channel_enable(DMA2_CHANNEL7, FALSE); //�ȹر�ͨ��/*

    while (dma_flag_get((uint32_t)DMA2_CHANNEL7) != FALSE);   //ȷ��DMA���Ա�����/*

    dma_flag_clear((uint32_t)DMA2_CHANNEL7); //���DMA2_Stream7������ɱ��?

//    //DMA������?DMA����ʣ����?*
//    len = REBUFF_SIZE - DMA_GetCurrDataCounter (USART1_RX_DMA_Stream) ;

    dma_data_number_set(DMA2_CHANNEL7, SENDBUFF7_SIZE); //д�봫�����?*

    dma_channel_enable(DMA2_CHANNEL7, TRUE); //����ͨ��/*
}

/**
  * @brief  printf��DMAʵ��
  * @param  ��
  * @retval ��
  */
void DMA_Printf(usart_type* USARTx,const char *format, ...) //���ݺ���/*�γɲ����б�
{
    u32 len;
    va_list args;
    //����ָ�����?*
    //ʹָ�� ָ�� �����б��ĵ�һ������0*
    va_start(args, format);
    //��format���ֽ�ת������SendBuff/*����ֵΪ�ֽڳ���/*vsprintf (�����ֽ�)
	if(USARTx == USART1) 
	{		
		//while(dma_flag_get((uint32_t)DMA1_CHANNEL1)==FALSE);//�ȴ�����������?

		while(usart1_tx_dma_status);
		usart1_tx_dma_status=1;
		len = vsnprintf((char*)SendBuff, sizeof(SendBuff), (char*)format, args);
		if(len >= sizeof(SendBuff))
		{
			len = sizeof(SendBuff) - 1U;
		}
		USART1_Transmit_DMA(len);
	}
	else if(USARTx == USART2) 
	{
		while(usart2_tx_dma_status);
		usart2_tx_dma_status=1;
		len = vsnprintf((char*)SendBuff2, sizeof(SendBuff2), (char*)format, args);
		if(len >= sizeof(SendBuff2))
		{
			len = sizeof(SendBuff2) - 1U;
		}
		USART2_Transmit_DMA(len);
	}
	else if(USARTx == USART3) 
	{
		while(usart3_tx_dma_status);
		usart3_tx_dma_status=1;
		len = vsnprintf((char*)SendBuff3, sizeof(SendBuff3), (char*)format, args);
		if(len >= sizeof(SendBuff3))
		{
			len = sizeof(SendBuff3) - 1U;
		}
		USART3_Transmit_DMA(len);
	}
	else if(USARTx == UART4) 
	{
		while(usart4_tx_dma_status);
		usart4_tx_dma_status=1;
		len = vsnprintf((char*)SendBuff4, sizeof(SendBuff4), (char*)format, args);
		if(len >= sizeof(SendBuff4))
		{
			len = sizeof(SendBuff4) - 1U;
		}
		USART4_Transmit_DMA(len);
	}
	else if(USARTx == UART5) 
	{
		while(usart5_tx_dma_status);
		usart5_tx_dma_status=1;
		len = vsnprintf((char*)SendBuff5, sizeof(SendBuff5), (char*)format, args);
		if(len >= sizeof(SendBuff5))
		{
			len = sizeof(SendBuff5) - 1U;
		}
		USART5_Transmit_DMA(len);
	}
	else if(USARTx == USART6) 
	{
		while(usart6_tx_dma_status);
		usart6_tx_dma_status=1;
		len = vsnprintf((char*)SendBuff6, sizeof(SendBuff6), (char*)format, args);
		if(len >= sizeof(SendBuff6))
		{
			len = sizeof(SendBuff6) - 1U;
		}
		USART6_Transmit_DMA(len);
	}
	else if(USARTx == UART7) 
	{
		while(usart7_tx_dma_status);
		usart7_tx_dma_status=1;
		len = vsnprintf((char*)SendBuff7, sizeof(SendBuff7), (char*)format, args);
		if(len >= sizeof(SendBuff7))
		{
			len = sizeof(SendBuff7) - 1U;
		}
		USART7_Transmit_DMA(len);
	}
    //�ر�ָ�����?*�ͷ���Դ
    va_end(args);
}



/**
  * @brief  USART�����ж�DMA���ݴ���
  * @param  ѡ�� �����Ĵ�������
  * @retval ��
  */
void USART_DATA_DMA(usart_type* USARTx)
{
	
    if(USARTx == USART1)
    {
        USART_DATA(USARTx);              //���ݽ���/*
				My_memset(ReBuff,sizeof(ReBuff));//�������?*
        //������DMA����/*
        USART1_Receive_DMA();
    }

    else if(USARTx == USART2)
    {
        USART_DATA(USARTx);                //���ݽ���/
				My_memset(ReBuff2,sizeof(ReBuff2));//�������?*

        //������DMA����/*/*�ر�DMA���䣬�������ݴ��������ݴ������ٿ���*/
        USART2_Receive_DMA();
    }

    else if(USARTx == USART3)
    {

       USART_DATA(USARTx);                //���ݽ���/*
		 	 My_memset(ReBuff3,sizeof(ReBuff3));//�������?*
			 uart3_rx_frame_cnt++;
			
        //������DMA����/*
				USART3_Receive_DMA();
    }
		
		else if(USARTx == UART4)
    {
        USART_DATA(USARTx);                //���ݽ���/*
				My_memset(ReBuff4,sizeof(ReBuff4));//�������?*
			
        //������DMA����/*
      USART4_Receive_DMA();
    }
		
		else if(USARTx == UART5)
    {
        USART_DATA(USARTx);                //���ݽ���/*
				My_memset(ReBuff5,sizeof(ReBuff5));//�������?*
				uart5_rx_frame_cnt++;
			
        //������DMA����/*
      USART5_Receive_DMA();
    }
		else if(USARTx == USART6)
    {
        USART_DATA(USARTx);                //���ݽ���/*
			  My_memset(ReBuff6,sizeof(ReBuff6));//�������?*
			
        //������DMA����/*
      USART6_Receive_DMA();
    }
		else if(USARTx == UART7)
    {
        USART_DATA(USARTx);                //���ݽ���/*
			  My_memset(ReBuff7,sizeof(ReBuff7));//�������?*
			  uart7_rx_frame_cnt++;
			
        //������DMA����/*
      USART7_Receive_DMA();
    }
}

/**
  * @brief  ������պ���?
  * @param  �����׵�ַ�����鳤�ȣ��ֽ�����
  * @retval ��
  */
static void My_memset(void *Buff,int len)
{
	int i;
	u8* buf;
	buf=(u8*)Buff;
  for(i=0;i<len;i++)*buf++='\0';
}




void DMA1_Channel1_IRQHandler(void)
{
  if(dma_flag_get(DMA1_FDT1_FLAG))							//�жϴ����Ƿ����?
  {
		dma_flag_clear(DMA1_FDT1_FLAG);
		usart_flag_clear(USART1, USART_TDC_FLAG);
    dma_channel_enable(DMA1_CHANNEL1, FALSE);
		usart1_tx_dma_status = 0;
  }
}
void DMA1_Channel2_IRQHandler(void)
{
  if(dma_flag_get(DMA1_FDT2_FLAG))							//�жϴ����Ƿ����?
  {
		dma_flag_clear(DMA1_FDT2_FLAG);
		usart_flag_clear(USART2, USART_TDC_FLAG);
    dma_channel_enable(DMA1_CHANNEL2, FALSE);
		usart2_tx_dma_status = 0;
  }
}
void DMA1_Channel3_IRQHandler(void)
{
  if(dma_flag_get(DMA1_FDT3_FLAG))							//�жϴ����Ƿ����?
  {
		dma_flag_clear(DMA1_FDT3_FLAG);
		usart_flag_clear(USART3, USART_TDC_FLAG);
    dma_channel_enable(DMA1_CHANNEL3, FALSE);
		usart3_tx_dma_status = 0;
  }
}
void DMA1_Channel4_IRQHandler(void)
{
  if(dma_flag_get(DMA1_FDT4_FLAG))							//�жϴ����Ƿ����?
  {
		dma_flag_clear(DMA1_FDT4_FLAG);
		usart_flag_clear(UART4, USART_TDC_FLAG);
    dma_channel_enable(DMA1_CHANNEL4, FALSE);
		usart4_tx_dma_status = 0;
  }
}
void DMA1_Channel5_IRQHandler(void)
{
  if(dma_flag_get(DMA1_FDT5_FLAG))							//�жϴ����Ƿ����?
  {
		dma_flag_clear(DMA1_FDT5_FLAG);
		usart_flag_clear(UART5, USART_TDC_FLAG);
    dma_channel_enable(DMA1_CHANNEL5, FALSE);
		usart5_tx_dma_status = 0;
  }
}
void DMA1_Channel6_IRQHandler(void)
{
  if(dma_flag_get(DMA1_FDT6_FLAG))							//�жϴ����Ƿ����?
  {
		dma_flag_clear(DMA1_FDT6_FLAG);
		usart_flag_clear(USART6, USART_TDC_FLAG);
    dma_channel_enable(DMA1_CHANNEL6, FALSE);
		usart6_tx_dma_status = 0;
  }
}
void DMA1_Channel7_IRQHandler(void)
{
  if(dma_flag_get(DMA1_FDT7_FLAG))							//�жϴ����Ƿ����?
  {
		dma_flag_clear(DMA1_FDT7_FLAG);
		usart_flag_clear(UART7, USART_TDC_FLAG);
    dma_channel_enable(DMA1_CHANNEL7, FALSE);
		usart7_tx_dma_status = 0;
  }
}



