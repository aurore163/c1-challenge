#include "main.h"
/**********************************PWM PWM PWM PWM PWM PWM PWM PWM PWM***************************************************************/
/**********************************PWM PWM PWM PWM PWM PWM PWM PWM PWM***************************************************************/
/**********************************PWM PWM PWM PWM PWM PWM PWM PWM PWM***************************************************************/
void TIM1_PWM_Init(u16 arr,u16 psc)
{
	gpio_init_type gpio_init_struct;
	tmr_output_config_type tmr_oc_init_structure;
	crm_periph_clock_enable(CRM_TMR1_PERIPH_CLOCK, TRUE);	//开启tmr1时钟
	crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);	//开启gpioa时钟

	gpio_default_para_init(&gpio_init_struct);

	gpio_init_struct.gpio_pins = GPIO_PINS_8 ;					//PA8
	gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;		//推挽输出
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE;  				//无上下拉
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;					//复用
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init(GPIOA, &gpio_init_struct);

	tmr_base_init(TMR1, arr, psc);				//设置TMR1的预分频为1=0+1；重载值240=239+1；参数要减去1
	tmr_cnt_dir_set(TMR1, TMR_COUNT_UP);		//设置为向上计数方式

	tmr_output_default_para_init(&tmr_oc_init_structure);
	tmr_oc_init_structure.oc_mode = TMR_OUTPUT_CONTROL_PWM_MODE_A;	//PWM模式A
	tmr_oc_init_structure.oc_idle_state = FALSE;
	tmr_oc_init_structure.oc_polarity = TMR_OUTPUT_ACTIVE_HIGH;		//极性，高电平有效
	tmr_oc_init_structure.oc_output_state = TRUE;					//使能输出
	tmr_output_channel_config(TMR1, TMR_SELECT_CHANNEL_1, &tmr_oc_init_structure);	//设置TMR1的通道1

	tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_1, arr);							//设置TMR1的通道1的数据寄存器的值（占空比），60=59+1，
	tmr_output_channel_buffer_enable(TMR1, TMR_SELECT_CHANNEL_1, TRUE);				//设置TMR1的通道1的数据寄存器的值，溢出事件时更新

	tmr_period_buffer_enable(TMR1, TRUE);		//TMR1 的重载值，溢出事件时更新

	tmr_output_enable(TMR1, TRUE);			//使能输出，高级定时器特有。

	tmr_counter_enable(TMR1, TRUE);			//使能tmr,开始计数
}
void TIM3_PWM_Init(u16 arr,u16 psc)
{
	gpio_init_type gpio_init_struct;
	tmr_output_config_type tmr_oc_init_structure;
	
	crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_TMR3_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE);						//开启复用时钟
	gpio_pin_remap_config(SWJTAG_MUX_010,TRUE);									//关闭掉jtag,保留swd
	gpio_pin_remap_config(TMR3_MUX_11,TRUE);									//timer3 PWM io复用到 PC6 PC7 PC8 PC9
	
	gpio_default_para_init(&gpio_init_struct);
	gpio_init_struct.gpio_pins = GPIO_PINS_6 | GPIO_PINS_7 | GPIO_PINS_8 | GPIO_PINS_9;		//PA6
	gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;		//推挽
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE; 							//无上下拉
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;								//复用
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init(GPIOC, &gpio_init_struct);
	
	tmr_base_init(TMR3, arr, psc);				//设置TMR3的预分频为1=0+1；重载值480=479+1；（参数要减去1）
	tmr_cnt_dir_set(TMR3, TMR_COUNT_UP);		//设置为向上计数方式
	
	tmr_output_default_para_init(&tmr_oc_init_structure);
	tmr_oc_init_structure.oc_mode = TMR_OUTPUT_CONTROL_PWM_MODE_A;	//PWM模式A
	tmr_oc_init_structure.oc_idle_state = FALSE;
	tmr_oc_init_structure.oc_polarity = TMR_OUTPUT_ACTIVE_HIGH;		//极性，高电平有效
	tmr_oc_init_structure.oc_output_state = TRUE;					//使能输出
	
	tmr_output_channel_config(TMR3, TMR_SELECT_CHANNEL_1, &tmr_oc_init_structure);	//设置TMR3的通道1
	tmr_channel_value_set(TMR3, TMR_SELECT_CHANNEL_1, arr);										//设置TMR3的通道1的数据寄存器的值（占空比），120=119+1，
	tmr_output_channel_buffer_enable(TMR3, TMR_SELECT_CHANNEL_1, TRUE);				//设置TMR3的通道1的数据寄存器的值，溢出事件时更新

	tmr_period_buffer_enable(TMR3, TRUE);		//TMR3 的重载值，溢出事件更新
	tmr_counter_enable(TMR3, TRUE);					//使能tmr,开始计数
}

void TIM9_PWM_Init(u16 arr,u16 psc)
{
	gpio_init_type gpio_init_struct;
	tmr_output_config_type tmr_oc_init_structure;
	
	crm_periph_clock_enable(CRM_GPIOE_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_TMR9_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE);						//开启复用时钟
	gpio_pin_remap_config(SWJTAG_MUX_010,TRUE);									//关闭掉jtag,保留swd
	gpio_pin_remap_config(TMR9_MUX,TRUE);									//timer9 PWM io复用到 PE5 PE6
	
	gpio_default_para_init(&gpio_init_struct);
	gpio_init_struct.gpio_pins = GPIO_PINS_5 | GPIO_PINS_6 ;		//
	gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;		//推挽
	gpio_init_struct.gpio_pull = GPIO_PULL_NONE; 							//无上下拉
	gpio_init_struct.gpio_mode = GPIO_MODE_MUX;								//复用
	gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
	gpio_init(GPIOE, &gpio_init_struct);
	
	tmr_base_init(TMR9, arr, psc);				//设置TMR9的预分频为1=0+1；重载值480=479+1；（参数要减去1）
	tmr_cnt_dir_set(TMR9, TMR_COUNT_UP);		//设置为向上计数方式
	
	tmr_output_default_para_init(&tmr_oc_init_structure);
	tmr_oc_init_structure.oc_mode = TMR_OUTPUT_CONTROL_PWM_MODE_A;	//PWM模式A
	tmr_oc_init_structure.oc_idle_state = FALSE;
	tmr_oc_init_structure.oc_polarity = TMR_OUTPUT_ACTIVE_HIGH;		//极性，高电平有效
	tmr_oc_init_structure.oc_output_state = TRUE;					//使能输出
	
	tmr_output_channel_config(TMR9, TMR_SELECT_CHANNEL_1, &tmr_oc_init_structure);	//设置TMR9的通道1
	tmr_channel_value_set(TMR9, TMR_SELECT_CHANNEL_1, arr);										//设置TMR9的通道1的数据寄存器的值（占空比），120=119+1，
	tmr_output_channel_buffer_enable(TMR9, TMR_SELECT_CHANNEL_1, TRUE);				//设置TMR9的通道1的数据寄存器的值，溢出事件时更新

	tmr_output_channel_config(TMR9, TMR_SELECT_CHANNEL_2, &tmr_oc_init_structure);	//设置TMR9的通道2
	tmr_channel_value_set(TMR9, TMR_SELECT_CHANNEL_2, arr);										//设置TMR9的通道2的数据寄存器的值（占空比），120=119+1，
	tmr_output_channel_buffer_enable(TMR9, TMR_SELECT_CHANNEL_2, TRUE);				//设置TMR9的通道2的数据寄存器的值，溢出事件时更新

	tmr_period_buffer_enable(TMR9, TRUE);		//TMR9 的重载值，溢出事件更新
	tmr_counter_enable(TMR9, TRUE);					//使能tmr,开始计数
}
/**********************************PWM PWM PWM PWM PWM PWM PWM PWM PWM***************************************************************/
/**********************************PWM PWM PWM PWM PWM PWM PWM PWM PWM***************************************************************/
/**********************************PWM PWM PWM PWM PWM PWM PWM PWM PWM***************************************************************/









/*******************************************定时器溢出中断**************************************************************/
/*******************************************定时器溢出中断**************************************************************/
/*******************************************定时器溢出中断**************************************************************/

/*************????????？   必须开启定时器1才能用其他定时器   ?????????***************/
void TIM1_Int_Init(u16 arr,u16 psc)
{
	/* enable tmr1 clock */
	crm_periph_clock_enable(CRM_TMR1_PERIPH_CLOCK, TRUE);
		
	/* time base configuration */
	tmr_base_init(TMR1, arr, psc);
	tmr_cnt_dir_set(TMR1, TMR_COUNT_UP);
	
  nvic_irq_enable(TMR1_OVF_TMR10_IRQn, 3, 0);
	
	/* overflow interrupt enable */
  tmr_interrupt_enable(TMR1, TMR_OVF_INT, TRUE);
	
  /* enable tmr1 */
  tmr_counter_enable(TMR1, TRUE);
}
/*************????????？   必须开启定时器1才能用其他定时器   ?????????***************/


void TIM2_Int_Init(u16 arr,u16 psc)
{
	/* enable tmr1 clock */
	crm_periph_clock_enable(CRM_TMR2_PERIPH_CLOCK, TRUE);
		
	/* time base configuration */
	tmr_base_init(TMR2, arr, psc);
	tmr_cnt_dir_set(TMR2, TMR_COUNT_UP);
	
  nvic_irq_enable(TMR1_OVF_TMR10_IRQn, 3, 0);
	
	/* overflow interrupt enable */
  tmr_interrupt_enable(TMR2, TMR_OVF_INT, TRUE);
	
  /* enable tmr1 */
  tmr_counter_enable(TMR2, TRUE);
}
void TIM4_Int_Init(u16 arr,u16 psc)
{
	/* enable tmr4 clock */
	crm_periph_clock_enable(CRM_TMR4_PERIPH_CLOCK, TRUE);
	
	/* time base configuration */
	tmr_base_init(TMR4, arr, psc);
	tmr_cnt_dir_set(TMR4, TMR_COUNT_UP);
	
	nvic_irq_enable(TMR1_OVF_TMR10_IRQn, 3, 0);
	
	/* overflow interrupt enable */
  tmr_interrupt_enable(TMR4, TMR_OVF_INT, TRUE);
	
  /* enable tmr4 */
  tmr_counter_enable(TMR4, TRUE);
}
void TIM5_Int_Init(u16 arr,u16 psc)
{
	/* enable tmr4 clock */
	crm_periph_clock_enable(CRM_TMR5_PERIPH_CLOCK, TRUE);
	
	/* time base configuration */
	tmr_base_init(TMR5, arr, psc);
	tmr_cnt_dir_set(TMR5, TMR_COUNT_UP);
	
	nvic_irq_enable(TMR1_OVF_TMR10_IRQn, 3, 0);
	
	/* overflow interrupt enable */
  tmr_interrupt_enable(TMR5, TMR_OVF_INT, TRUE);
	
  /* enable tmr4 */
  tmr_counter_enable(TMR5, TRUE);
}
void TIM6_Int_Init(u16 arr,u16 psc)
{
	/* enable tmr4 clock */
	crm_periph_clock_enable(CRM_TMR6_PERIPH_CLOCK, TRUE);
	
	/* time base configuration */
	tmr_base_init(TMR6, arr, psc);
	tmr_cnt_dir_set(TMR6, TMR_COUNT_UP);
	
	nvic_irq_enable(TMR1_OVF_TMR10_IRQn, 3, 0);
	
	/* overflow interrupt enable */
  tmr_interrupt_enable(TMR6, TMR_OVF_INT, TRUE);
	
  /* enable tmr4 */
  tmr_counter_enable(TMR6, TRUE);
}
void TIM7_Int_Init(u16 arr,u16 psc)
{
	/* enable tmr4 clock */
	crm_periph_clock_enable(CRM_TMR7_PERIPH_CLOCK, TRUE);
	
	/* time base configuration */
	tmr_base_init(TMR7, arr, psc);
	tmr_cnt_dir_set(TMR7, TMR_COUNT_UP);
	
	nvic_irq_enable(TMR1_OVF_TMR10_IRQn, 3, 0);
	
	/* overflow interrupt enable */
  tmr_interrupt_enable(TMR7, TMR_OVF_INT, TRUE);
	
  /* enable tmr4 */
  tmr_counter_enable(TMR7, TRUE);
}
/*******************************************定时器溢出中断**************************************************************/
/*******************************************定时器溢出中断**************************************************************/
/*******************************************定时器溢出中断**************************************************************/






/***************************************************************  配置在上，中断在下  ******************************************************************************/
/***************************************************************  配置在上，中断在下  ******************************************************************************/
/***************************************************************  配置在上，中断在下  ******************************************************************************/
/***************************************************************  配置在上，中断在下  ******************************************************************************/



void TMR1_OVF_TMR10_IRQHandler(void)
{
	if(tmr_flag_get(TMR1, TMR_OVF_FLAG) != RESET)
  {
    tmr_flag_clear(TMR1, TMR_OVF_FLAG);
		//M3508_Moto_Control();
  }
	if(tmr_flag_get(TMR2, TMR_OVF_FLAG) != RESET)
  {
    tmr_flag_clear(TMR2, TMR_OVF_FLAG);
    /* Do not print from timer IRQ; it can corrupt DMA debug output. */
  }
	if(tmr_flag_get(TMR4, TMR_OVF_FLAG) != RESET)
  {
    tmr_flag_clear(TMR4, TMR_OVF_FLAG);
    /* Do not print from timer IRQ; it can corrupt DMA debug output. */
  }
	if(tmr_flag_get(TMR5, TMR_OVF_FLAG) != RESET)
  {
    tmr_flag_clear(TMR5, TMR_OVF_FLAG);
    /* Do not print from timer IRQ; it can corrupt DMA debug output. */
  }
	if(tmr_flag_get(TMR6, TMR_OVF_FLAG) != RESET)
  {
    tmr_flag_clear(TMR6, TMR_OVF_FLAG);
    /* Do not print from timer IRQ; it can corrupt DMA debug output. */
  }
	if(tmr_flag_get(TMR7, TMR_OVF_FLAG) != RESET)
  {
    tmr_flag_clear(TMR7, TMR_OVF_FLAG);
    /* Do not print from timer IRQ; it can corrupt DMA debug output. */
  }
}
