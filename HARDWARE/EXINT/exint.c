#include "main.h"
void EXINT_Init(void)
{
	exint_init_type exint_init_struct;
	  /* enable the button clock */
  crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE);
	gpio_exint_line_config(GPIO_PORT_SOURCE_GPIOE, GPIO_PINS_SOURCE2);
	gpio_exint_line_config(GPIO_PORT_SOURCE_GPIOE, GPIO_PINS_SOURCE3);
	gpio_exint_line_config(GPIO_PORT_SOURCE_GPIOE, GPIO_PINS_SOURCE4);
	
  exint_default_para_init(&exint_init_struct);
  exint_init_struct.line_enable = TRUE;
  exint_init_struct.line_mode = EXINT_LINE_INTERRUPUT;
  exint_init_struct.line_polarity = EXINT_TRIGGER_FALLING_EDGE;
	
	exint_init_struct.line_select = EXINT_LINE_2;
	exint_init(&exint_init_struct);
	nvic_irq_enable(EXINT2_IRQn, 4, 0);
	
	exint_init_struct.line_select = EXINT_LINE_3;
	exint_init(&exint_init_struct);
	nvic_irq_enable(EXINT3_IRQn, 4, 0);
	
	exint_init_struct.line_select = EXINT_LINE_4;
	exint_init(&exint_init_struct);
	nvic_irq_enable(EXINT4_IRQn, 4, 0);
}

int flag_PE2  = 0;
int flag_PE3  = 0;
int flag_PE4  = 0;

void EXINT2_IRQHandler(void)
{
  if(exint_flag_get(EXINT_LINE_2) != RESET)
  {
		if(gpio_input_data_bit_read(GPIOE,GPIO_PINS_2)==RESET)		//检测移动到限位，进行数据校准，并且反向运动放在创坏机构
		{
			flag_PE2 = 1;
		}
    exint_flag_clear(EXINT_LINE_2);
  }
}

void EXINT3_IRQHandler(void)
{
  if(exint_flag_get(EXINT_LINE_3) != RESET)
  {
		if(gpio_input_data_bit_read(GPIOE,GPIO_PINS_3)==RESET)
		{
			flag_PE3 = 1;
		}
    exint_flag_clear(EXINT_LINE_3);
  }
}

void EXINT4_IRQHandler(void)
{
  if(exint_flag_get(EXINT_LINE_4) != RESET)
  {
		if(gpio_input_data_bit_read(GPIOE,GPIO_PINS_4)==RESET)
		{
			flag_PE4 = 1;
		}
    exint_flag_clear(EXINT_LINE_4);
  }
}

