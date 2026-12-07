#include "main.h"

/* support printf function, usemicrolib is unnecessary  支持printf功能，usemicrolib是不必要的 */
#if (__ARMCC_VERSION > 6000000)
  __asm (".global __use_no_semihosting\n\t");
  void _sys_exit(int x)
  {
    x = x;
  }
  /* __use_no_semihosting was requested, but _ttywrch was */
  void _ttywrch(int ch)
  {
    ch = ch;
  }
  FILE __stdout;
#else
 #ifdef __CC_ARM
  #pragma import(__use_no_semihosting)
  struct __FILE
  {
    int handle;
  };
  FILE __stdout;
  void _sys_exit(int x)
  {
    x = x;
  }
  /* __use_no_semihosting was requested, but _ttywrch was */
  void _ttywrch(int ch)
  {
    ch = ch;
  }
 #endif
#endif

#if defined (__GNUC__) && !defined (__clang__)
  #define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
  #define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

/**
  * @brief  retargets the c library printf function to the usart.  将 C 库 PrintF 函数重新定位到 USART。
  * @param  none
  * @retval none
  */
PUTCHAR_PROTOTYPE
{
  while(usart_flag_get(USART1, USART_TDBE_FLAG) == RESET);
  usart_data_transmit(USART1, (uint16_t)ch);
  while(usart_flag_get(USART1, USART_TDC_FLAG) == RESET);
  return ch;
}

#if (defined (__GNUC__) && !defined (__clang__)) || (defined (__ICCARM__))
#if defined (__GNUC__) && !defined (__clang__)
int _write(int fd, char *pbuffer, int size)
#elif defined ( __ICCARM__ )
#pragma module_name = "?__write"
int __write(int fd, char *pbuffer, int size)
#endif
{
  for(int i = 0; i < size; i ++)
  {
    while(usart_flag_get(PRINT_UART1, USART_TDBE_FLAG) == RESET);
    usart_data_transmit(PRINT_UART1, (uint16_t)(*pbuffer++));
    while(usart_flag_get(PRINT_UART1, USART_TDC_FLAG) == RESET);
  }

  return size;
}
#endif




void Usart_Init(usart_type* usart_x,gpio_type *txio, int txpin, gpio_type *rxio, int rxpin,int boundrate)
{
	gpio_init_type gpio_init_struct;
	gpio_default_para_init(&gpio_init_struct);
	
	switch((uint32_t)usart_x)
	{
		case USART1_BASE:{
			crm_periph_clock_enable(CRM_USART1_PERIPH_CLOCK, TRUE);
			crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);
			nvic_irq_enable(USART1_IRQn, 2, 0);
			break;
		}
		case USART2_BASE:{
			crm_periph_clock_enable(CRM_USART2_PERIPH_CLOCK, TRUE);
			crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);
			nvic_irq_enable(USART2_IRQn, 2, 0);
			break;
		}
		case USART3_BASE:{
			crm_periph_clock_enable(CRM_USART3_PERIPH_CLOCK, TRUE);
			crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);
			nvic_irq_enable(USART3_IRQn, 2, 0);
			break;
		}
		case UART4_BASE:{
			crm_periph_clock_enable(CRM_UART4_PERIPH_CLOCK, TRUE);
			crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
			nvic_irq_enable(UART4_IRQn, 2, 0);
			break;
		}
		case UART5_BASE:{
			crm_periph_clock_enable(CRM_UART5_PERIPH_CLOCK, TRUE);
			crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
			crm_periph_clock_enable(CRM_GPIOD_PERIPH_CLOCK, TRUE);
			nvic_irq_enable(UART5_IRQn, 2, 0);
			break;
		}
		case USART6_BASE:{
			crm_periph_clock_enable(CRM_USART6_PERIPH_CLOCK, TRUE);
			crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
			nvic_irq_enable(USART6_IRQn, 2, 0);
			break;
		}
		case UART7_BASE:{
			crm_periph_clock_enable(CRM_UART7_PERIPH_CLOCK, TRUE);
			crm_periph_clock_enable(CRM_GPIOE_PERIPH_CLOCK, TRUE);
			nvic_irq_enable(UART7_IRQn, 2, 0);
			break;
		}
		default:
			break;
	}
	
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
  gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;			//推挽输出模式
  gpio_init_struct.gpio_mode = GPIO_MODE_MUX;										//复用功能
  gpio_init_struct.gpio_pins = txpin;
  gpio_init_struct.gpio_pull = GPIO_PULL_NONE;									//浮空
  gpio_init(txio, &gpio_init_struct);
	
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = rxpin;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(rxio, &gpio_init_struct);
	
	usart_init(usart_x, boundrate, USART_DATA_8BITS, USART_STOP_1_BIT);
	
	usart_transmitter_enable(usart_x, TRUE);
  usart_receiver_enable(usart_x, TRUE);
	usart_dma_transmitter_enable(usart_x, TRUE);
  usart_dma_receiver_enable(usart_x, TRUE);
	
	usart_interrupt_enable(usart_x, USART_IDLE_INT, TRUE);
	
	usart_enable(usart_x, TRUE);
}
































/*********************************************************USART1初始化*****************************************************************/
/*********************************************************USART1初始化*****************************************************************/
void USART1_Init(uint32_t baudrate)
{
	gpio_init_type gpio_init_struct;

	#if defined (__GNUC__) && !defined (__clang__)
	setvbuf(stdout, NULL, _IONBF, 0);
	#endif

	/* enable the uart and gpio clock */
	crm_periph_clock_enable(CRM_USART1_PERIPH_CLOCK, TRUE);
	
/*********************************************************USART1 PA9 PA10初始化*****************************************************************/
	crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);
	gpio_default_para_init(&gpio_init_struct);
	/* configure the uart tx pin */
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
	gpio_init_struct.gpio_pins = GPIO_PINS_9;
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
	gpio_init(GPIOA, &gpio_init_struct);
	/* configure the uart rx pin */
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = GPIO_PINS_10;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(GPIOA, &gpio_init_struct);
/*********************************************************USART1 PA9 PA10初始化*****************************************************************/

///*********************************************************USART1 PB6 PB7初始化*****************************************************************/
//	crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);
//	gpio_default_para_init(&gpio_init_struct);
//	/* configure the uart tx pin */
//	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
//	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
//	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
//	gpio_init_struct.gpio_pins = GPIO_PINS_6;
//	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
//	gpio_init(GPIOB, &gpio_init_struct);
//	/* configure the uart rx pin */
//	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
//	gpio_init_struct.gpio_pins = GPIO_PINS_7;
//	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
//	gpio_init(GPIOB, &gpio_init_struct);
///*********************************************************USART1 PB6 PB7初始化*****************************************************************/
	nvic_irq_enable(USART1_IRQn, 2, 0);
	
	/* configure uart param */
	usart_init(USART1, baudrate, USART_DATA_8BITS, USART_STOP_1_BIT);

	/* enable uart transmitter and receiver */
	usart_transmitter_enable(USART1, TRUE);
	usart_receiver_enable(USART1, TRUE);
	
	usart_dma_transmitter_enable(USART1, TRUE);
  usart_dma_receiver_enable(USART1, TRUE);

	/* enable uart receive_interrupt */
	usart_interrupt_enable(USART1, USART_IDLE_INT, TRUE);

	/* enable usart1 */
	usart_enable(USART1, TRUE);
}
void USART1_IRQHandler(void)
{
//	if(USART1->ctrl1_bit.rdbfien != RESET)
//	{
		if(usart_flag_get(USART1, USART_IDLEF_FLAG) != RESET)
		{
			usart_flag_clear(USART1, USART_IDLEF_FLAG);
//			USART1->dt ;
//			USART1->sts ;
			USART_DATA_DMA(USART1);//通知移出DMA数组中的数据
		}
//	}
}

/*********************************************************USART2初始化*****************************************************************/
/*********************************************************USART2初始化*****************************************************************/
#if !USART2_TO_RS485_EN
void USART2_Init(uint32_t baudrate)
{
	gpio_init_type gpio_init_struct;
	/* enable the uart and gpio clock */
	crm_periph_clock_enable(CRM_USART2_PERIPH_CLOCK, TRUE);
	
/*********************************************************USART2 PA2 PA3初始化*****************************************************************/
	crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);
	gpio_default_para_init(&gpio_init_struct);
	/* configure the uart tx pin */
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
	gpio_init_struct.gpio_pins = GPIO_PINS_2;
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
	gpio_init(GPIOA, &gpio_init_struct);
	/* configure the uart rx pin */
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = GPIO_PINS_3;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(GPIOA, &gpio_init_struct);
/*********************************************************USART2 PA2 PA3初始化*****************************************************************/
	
///*********************************************************USART2 PD5 PD6初始化*****************************************************************/
//	crm_periph_clock_enable(CRM_GPIOD_PERIPH_CLOCK, TRUE);
//	gpio_default_para_init(&gpio_init_struct);
//	/* configure the uart tx pin */
//	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
//	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
//	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
//	gpio_init_struct.gpio_pins = GPIO_PINS_5;
//	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
//	gpio_init(GPIOD, &gpio_init_struct);
//	/* configure the uart rx pin */
//	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
//	gpio_init_struct.gpio_pins = GPIO_PINS_6;
//	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
//	gpio_init(GPIOD, &gpio_init_struct);
///*********************************************************USART2 PD5 PD6初始化*****************************************************************/
	nvic_irq_enable(USART2_IRQn, 2, 0);
	
	/* configure uart param */
	usart_init(USART2, baudrate, USART_DATA_8BITS, USART_STOP_1_BIT);

	/* enable uart transmitter and receiver */
	usart_transmitter_enable(USART2, TRUE);
	usart_receiver_enable(USART2, TRUE);
	
	usart_dma_transmitter_enable(USART2, TRUE);
  usart_dma_receiver_enable(USART2, TRUE);

	/* enable uart receive_interrupt */
	usart_interrupt_enable(USART2, USART_IDLE_INT, TRUE);

	/* enable usart2 */
	usart_enable(USART2, TRUE);
}
void USART2_IRQHandler(void)
{
	if(usart_flag_get(USART2, USART_IDLEF_FLAG) != RESET)
	{
		usart_flag_clear(USART2, USART_IDLEF_FLAG);
		USART_DATA_DMA(USART2);//通知移出DMA数组中的数据
	}
}
#endif

/*********************************************************USART3初始化*****************************************************************/
/*********************************************************USART3初始化*****************************************************************/
#if !USART3_TO_RS485_EN
void USART3_Init(uint32_t baudrate)
{
	gpio_init_type gpio_init_struct;
	/* enable the uart and gpio clock */
	crm_periph_clock_enable(CRM_USART3_PERIPH_CLOCK, TRUE);
	
	
	/*********************************************************USART3 PB10 PB11初始化*****************************************************************/
	crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);
	gpio_default_para_init(&gpio_init_struct);
	/* configure the uart tx pin */
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
	gpio_init_struct.gpio_pins = GPIO_PINS_10;
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
	gpio_init(GPIOB, &gpio_init_struct);
	/* configure the uart tx pin */
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = GPIO_PINS_11;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(GPIOB, &gpio_init_struct);
  /*********************************************************USART3 PB10 PB11初始化*****************************************************************/

//	/*********************************************************USART3 PD8 PD9初始化*****************************************************************/
//	crm_periph_clock_enable(CRM_GPIOD_PERIPH_CLOCK, TRUE);
//	gpio_default_para_init(&gpio_init_struct);
//	gpio_pin_remap_config(USART3_GMUX_0011,TRUE);//0011对应USART3 PD8 PD9这两个引脚
//	/* configure the uart tx pin */
//	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
//	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
//	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
//	gpio_init_struct.gpio_pins = GPIO_PINS_8;
//	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
//	gpio_init(GPIOD, &gpio_init_struct);
//	/* configure the uart rx pin */
//	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
//	gpio_init_struct.gpio_pins = GPIO_PINS_9;
//	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
//	gpio_init(GPIOD, &gpio_init_struct);
//	/*********************************************************USART3 PD8 PD9初始化*****************************************************************/
	
	nvic_irq_enable(USART3_IRQn, 2, 0);
	
	/* configure uart param */
	usart_init(USART3, baudrate, USART_DATA_8BITS, USART_STOP_1_BIT);

	/* enable uart transmitter and receiver */
	usart_transmitter_enable(USART3, TRUE);
	usart_receiver_enable(USART3, TRUE);

	usart_dma_transmitter_enable(USART3, TRUE);
  usart_dma_receiver_enable(USART3, TRUE);
	
	/* enable uart receive_interrupt */
	usart_interrupt_enable(USART3, USART_IDLE_INT, TRUE);

	/* enable usart1 */
	usart_enable(USART3, TRUE);
}
uint16_t usart3_len = 0;              // 已接收字节数（实时累计）
uint8_t usart3_frame_complete = 0;    // 帧完成标志（1=一帧接收完毕）
void USART3_IRQHandler(void)
{
	volatile static int num3; 
	
	if(usart_flag_get(USART3, USART_IDLEF_FLAG) != RESET)
	{
		usart_flag_clear(USART3, USART_IDLEF_FLAG);
		USART_DATA_DMA(USART3);//通知移出DMA数组中的数据
		
		
		
		
//		num3=REBUFF3_SIZE - dma_data_number_get(DMA2_CHANNEL3) - 1;      //计算尾指针位置，更新尾指针
//		usart3_end=ReBuff3+num3;
	}
}
#endif
/*********************************************************USART4初始化*****************************************************************/
/*********************************************************USART4初始化*****************************************************************/
void USART4_Init(uint32_t baudrate)
{
	gpio_init_type gpio_init_struct;
	/* enable the uart and gpio clock */
	crm_periph_clock_enable(CRM_UART4_PERIPH_CLOCK, TRUE);
	
/*********************************************************USART4初始化 PC10 PC11初始化*****************************************************************/	
	crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
	gpio_default_para_init(&gpio_init_struct);
	/* configure the uart tx pin */
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
	gpio_init_struct.gpio_pins = GPIO_PINS_10;
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
	gpio_init(GPIOC, &gpio_init_struct);
	/* configure the uart rx pin */
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = GPIO_PINS_11;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(GPIOC, &gpio_init_struct);
/*********************************************************USART4初始化 PC10 PC11初始化*****************************************************************/
	
	
	
	nvic_irq_enable(UART4_IRQn, 2, 0);
	
	/* configure uart param */
	usart_init(UART4, baudrate, USART_DATA_8BITS, USART_STOP_1_BIT);

	/* enable uart transmitter and receiver */
	usart_transmitter_enable(UART4, TRUE);
	usart_receiver_enable(UART4, TRUE);
	
	usart_dma_transmitter_enable(UART4, TRUE);
  usart_dma_receiver_enable(UART4, TRUE);

	/* enable uart receive_interrupt */
	usart_interrupt_enable(UART4, USART_IDLE_INT, TRUE);

	/* enable UART4 */
	usart_enable(UART4, TRUE);
}
void UART4_IRQHandler(void)
{
	volatile static int num4; 
	
	if(usart_flag_get(UART4, USART_IDLEF_FLAG) != RESET)
	{
		//DMA_Printf(USART1,"333\n");
		//usart_data_receive(UART4);
		usart_flag_clear(UART4, USART_IDLEF_FLAG);
		//USART_DATA_DMA(UART4);//通知移出DMA数组中的数据	
		num4=REBUFF4_SIZE - dma_data_number_get(DMA2_CHANNEL4) - 1;      //计算尾指针位置，更新尾指针
		usart4_end=ReBuff4+num4;
		
		//DMA_Printf(USART1,"111\n");
	}
}

/*********************************************************UART5初始化*****************************************************************/
/*********************************************************UART5初始化*****************************************************************/
void USART5_Init(uint32_t baudrate)
{
	gpio_init_type gpio_init_struct;

	/* enable the uart and gpio clock */
	crm_periph_clock_enable(CRM_UART5_PERIPH_CLOCK, TRUE);
	
///*********************************************************USART5初始化 PB8 PB9初始化*****************************************************************/	
//	crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);
//	gpio_default_para_init(&gpio_init_struct);
//	/* configure the uart tx pin */
//	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
//	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
//	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
//	gpio_init_struct.gpio_pins = GPIO_PINS_9;
//	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
//	gpio_init(GPIOB, &gpio_init_struct);
//	/* configure the uart rx pin */
//	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
//	gpio_init_struct.gpio_pins = GPIO_PINS_8;
//	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
//	gpio_init(GPIOB, &gpio_init_struct);
///*********************************************************USART5初始化 PB8 PB9初始化*****************************************************************/	


/*********************************************************USART5初始化 PC12 PD2初始化*****************************************************************/	
	crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_GPIOD_PERIPH_CLOCK, TRUE);
	gpio_default_para_init(&gpio_init_struct);
	/* configure the uart tx pin */
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
	gpio_init_struct.gpio_pins = GPIO_PINS_12;
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
	gpio_init(GPIOC, &gpio_init_struct);
	/* configure the uart rx pin */
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = GPIO_PINS_2;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(GPIOD, &gpio_init_struct);
/*********************************************************USART5初始化 PC12 PD2初始化*****************************************************************/

	nvic_irq_enable(UART5_IRQn, 2, 0);
	
	/* configure uart param */
	usart_init(UART5, baudrate, USART_DATA_8BITS, USART_STOP_1_BIT);

	/* enable uart transmitter and receiver */
	usart_transmitter_enable(UART5, TRUE);
	usart_receiver_enable(UART5, TRUE);
	
	usart_dma_transmitter_enable(UART5, TRUE);
  usart_dma_receiver_enable(UART5, TRUE);

	/* enable uart receive_interrupt */
	usart_interrupt_enable(UART5, USART_IDLE_INT, TRUE);

	/* enable UART5 */
	usart_enable(UART5, TRUE);
}
void UART5_IRQHandler(void)
{
	if(usart_flag_get(UART5, USART_IDLEF_FLAG) != RESET)
	{
		usart_flag_clear(UART5, USART_IDLEF_FLAG);
		USART_DATA_DMA(UART5);//通知移出DMA数组中的数据
	}
}

/*********************************************************USART6初始化*****************************************************************/
/*********************************************************USART6初始化*****************************************************************/
void USART6_Init(uint32_t baudrate)
{
	gpio_init_type gpio_init_struct;
	
	/* enable the uart and gpio clock */
	crm_periph_clock_enable(CRM_USART6_PERIPH_CLOCK, TRUE);
	
	
	crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
	gpio_default_para_init(&gpio_init_struct);
	/* configure the uart tx pin */
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
	gpio_init_struct.gpio_pins = GPIO_PINS_6;
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
	gpio_init(GPIOC, &gpio_init_struct);
	/* configure the uart tx pin */
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = GPIO_PINS_7;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(GPIOC, &gpio_init_struct);

	nvic_irq_enable(USART6_IRQn, 2, 0);
	
	/* configure uart param */
	usart_init(USART6, baudrate, USART_DATA_8BITS, USART_STOP_1_BIT);

	/* enable uart transmitter and receiver */
	usart_transmitter_enable(USART6, TRUE);
	usart_receiver_enable(USART6, TRUE);
	
	usart_dma_transmitter_enable(USART6, TRUE);
  usart_dma_receiver_enable(USART6, TRUE);

	/* enable uart receive_interrupt */
	usart_interrupt_enable(USART6, USART_IDLE_INT, TRUE);

	/* enable usart1 */
	usart_enable(USART6, TRUE);
}
void USART6_IRQHandler(void)
{
	volatile static int num6; 
	
	if(usart_flag_get(USART6, USART_IDLEF_FLAG) != RESET)
	{
		usart_flag_clear(USART6, USART_IDLEF_FLAG);
		//USART_DATA_DMA(USART3);//通知移出DMA数组中的数据
		
		
		
		
		num6=REBUFF6_SIZE - dma_data_number_get(DMA2_CHANNEL6) - 1;      //计算尾指针位置，更新尾指针
		usart6_end=ReBuff6+num6;
	}
}


/*********************************************************UART7初始化*****************************************************************/
/*********************************************************UART7初始化*****************************************************************/
void USART7_Init(uint32_t baudrate)
{
	gpio_init_type gpio_init_struct;

	/* enable the uart and gpio clock */
	crm_periph_clock_enable(CRM_UART7_PERIPH_CLOCK, TRUE);
	
	
	crm_periph_clock_enable(CRM_GPIOE_PERIPH_CLOCK, TRUE);

	gpio_default_para_init(&gpio_init_struct);

	/*****************  USART7初始化 PE7 PE8初始化 *****************************/
	/* configure the uart tx pin */
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
	gpio_init_struct.gpio_pins = GPIO_PINS_8;
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
	gpio_init(GPIOE, &gpio_init_struct);
	/* configure the uart rx pin */
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = GPIO_PINS_7;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(GPIOE, &gpio_init_struct);
	/*****************  USART7初始化 PE7 PE8初始化 *****************************/
	
	nvic_irq_enable(UART7_IRQn, 2, 0);
	/* configure uart param */
	usart_init(UART7, baudrate, USART_DATA_8BITS, USART_STOP_1_BIT);
	/* enable uart transmitter and receiver */
	usart_transmitter_enable(UART7, TRUE);
	usart_receiver_enable(UART7, TRUE);
	usart_dma_transmitter_enable(UART7, TRUE);
  usart_dma_receiver_enable(UART7, TRUE);
	/* enable uart receive_interrupt */
	usart_interrupt_enable(UART7, USART_IDLE_INT, TRUE);
	/* enable UART7 */
	usart_enable(UART7, TRUE);
}
void UART7_IRQHandler(void)
{
	if(usart_flag_get(UART7, USART_IDLEF_FLAG) != RESET)
	{
		usart_flag_clear(UART7, USART_IDLEF_FLAG);
		USART_DATA_DMA(UART7);//通知移出DMA数组中的数据
	}
}

/*********************************************************U8ART8初始化*****************************************************************/
/*********************************************************U8ART8初始化*****************************************************************/
void USART8_Init(uint32_t baudrate)
{
	gpio_init_type gpio_init_struct;

	/* enable the uart and gpio clock */
	crm_periph_clock_enable(CRM_UART8_PERIPH_CLOCK, TRUE);
	
	
	crm_periph_clock_enable(CRM_GPIOE_PERIPH_CLOCK, TRUE);
	gpio_default_para_init(&gpio_init_struct);
	/* configure the uart tx pin */
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
	gpio_init_struct.gpio_pins = GPIO_PINS_1;
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
	gpio_init(GPIOE, &gpio_init_struct);
	/* configure the uart rx pin */
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = GPIO_PINS_0;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(GPIOE, &gpio_init_struct);

	nvic_irq_enable(UART8_IRQn, 2, 0);
	
	/* configure uart param */
	usart_init(UART8, baudrate, USART_DATA_8BITS, USART_STOP_1_BIT);

	/* enable uart transmitter and receiver */
	usart_transmitter_enable(UART8, TRUE);
	usart_receiver_enable(UART8, TRUE);

	/* enable uart receive_interrupt */
	usart_interrupt_enable(UART8, USART_RDBF_INT, TRUE);
		usart_interrupt_enable(UART8, USART_RDBF_INT, TRUE);

	/* enable usart1 */
	usart_enable(UART8, TRUE);
}
void UART8_IRQHandler(void)
{
	if(usart_flag_get(UART8, USART_IDLEF_FLAG) != RESET)
	{
		usart_flag_clear(UART8, USART_IDLEF_FLAG);
		USART_DATA_DMA(UART8);//通知移出DMA数组中的数据
	}
}



/************************** 数组字符数据处理 ********************************/
int USART_number(char* str)
{
	int num = 0;
	int i = 0 , len = 0;
	if(str[0] != '\0')
	{
		num=0;
		len=strlen((const char*)str);//得到此次接收到的数据长度
		if(str[0]=='-')
		{
			for(i=1;i<len+1;i++)
			{
				if(str[i]>='0'&&str[i]<='9')  num+=(str[i]-48)*pow(10,len-i-1);
			}
			num=-num;
		}else
		{
			for(i=0;i<len;i++)
			{
				if(str[i]>='0'&&str[i]<='9')  num+=(str[i]-48)*pow(10,len-i-1);
			}
		}
		for(i=0;i<len + 1;i++) str[i] = '\0';
	}
	return num;
}






