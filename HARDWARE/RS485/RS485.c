#include "main.h"



#if USART2_TO_RS485_EN

void RS485_USART2_Init(uint32_t baudrate)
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

  gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
  gpio_init_struct.gpio_pins = GPIO_PINS_1;
  gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
  gpio_init(GPIOA, &gpio_init_struct);
	
	gpio_bits_reset(GPIOA, GPIO_PINS_1);//默认为接收模式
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

//  gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
//  gpio_init_struct.gpio_pins = GPIO_PINS_7;
//  gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
//  gpio_init(GPIOD, &gpio_init_struct);

//	gpio_bits_reset(GPIOD, GPIO_PINS_7);//默认为接收模式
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



#if USART3_TO_RS485_EN

void RS485_USART3_Init(uint32_t baudrate)
{
	gpio_init_type gpio_init_struct;
	/* enable the uart and gpio clock */
	crm_periph_clock_enable(CRM_USART3_PERIPH_CLOCK, TRUE);
	
//	/*********************************************************USART3 PB10 PB11初始化*****************************************************************/
//	crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);
//	gpio_default_para_init(&gpio_init_struct);
//	/* configure the uart tx pin */
//	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
//	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
//	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
//	gpio_init_struct.gpio_pins = GPIO_PINS_10;
//	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
//	gpio_init(GPIOB, &gpio_init_struct);
//	/* configure the uart tx pin */
//	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
//	gpio_init_struct.gpio_pins = GPIO_PINS_11;
//	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
//	gpio_init(GPIOB, &gpio_init_struct);
//  /*********************************************************USART3 PB10 PB11初始化*****************************************************************/

	/*********************************************************USART3 PD8 PD9初始化*****************************************************************/
	crm_periph_clock_enable(CRM_GPIOD_PERIPH_CLOCK, TRUE);
	gpio_default_para_init(&gpio_init_struct);
	gpio_pin_remap_config(USART3_GMUX_0011,TRUE);//0011对应USART3 PD8 PD9这两个引脚
	/* configure the uart tx pin */
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
	gpio_init_struct.gpio_pins = GPIO_PINS_8;
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
	gpio_init(GPIOD, &gpio_init_struct);
	/* configure the uart rx pin */
	gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;									//输入模式
	gpio_init_struct.gpio_pins = GPIO_PINS_9;
	gpio_init_struct.gpio_pull = GPIO_PULL_UP;										//上拉
	gpio_init(GPIOD, &gpio_init_struct);

  gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
  gpio_init_struct.gpio_pins = GPIO_PINS_10;
  gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
  gpio_init(GPIOD, &gpio_init_struct);
	
	gpio_bits_set(GPIOD, GPIO_PINS_10);//默认为接收模式
	/*********************************************************USART3 PD8 PD9初始化*****************************************************************/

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
void USART3_IRQHandler(void)
{
	if(usart_flag_get(USART3, USART_IDLEF_FLAG) != RESET)
	{
		usart_flag_clear(USART3, USART_IDLEF_FLAG);
		USART_DATA_DMA(USART3);//通知移出DMA数组中的数据
	}
}

#endif



