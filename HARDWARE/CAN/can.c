#include "main.h"

/****************************************************************************CAN1初始化*****************************************************************/
/****************************************************************************CAN1初始化*****************************************************************/
/****************************************************************************CAN1初始化*****************************************************************/

void CAN1_Init(void)
{
	gpio_init_type       gpio_init_struct;
	can_base_type        can_base_struct;
	can_baudrate_type    can_baudrate_struct;
	can_filter_init_type can_filter_init_struct;

	/* 使能 CAN 时钟 */
	crm_periph_clock_enable(CRM_CAN1_PERIPH_CLOCK, TRUE);

		/***************************************************** 使用CAN1的PA11,PA12引脚 **********************************************************/
		crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);//唤醒时钟
		crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE);//外设复用功能开启
		//  gpio_pin_remap_config(CAN1_GMUX_0010,TRUE);//0010对应PB8、PB9这两个引脚

		gpio_default_para_init(&gpio_init_struct);
		/* can tx pin */
		gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
		gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;//推挽输出
		gpio_init_struct.gpio_mode = GPIO_MODE_MUX;//复用模式
		gpio_init_struct.gpio_pins = GPIO_PINS_12;
		gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
		gpio_init(GPIOA, &gpio_init_struct);
		/* can rx pin */
		gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
		gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;//输入
		gpio_init_struct.gpio_pins = GPIO_PINS_11;
		gpio_init_struct.gpio_pull = GPIO_PULL_UP;
		gpio_init(GPIOA, &gpio_init_struct);
		/***************************************************** 使用CAN1的PA11,PA12引脚 **********************************************************/

	/* can 基础配置 */
	can_default_para_init(&can_base_struct);			/* 初始化 CAN 基础配置结构体  */
	can_base_struct.mode_selection = CAN_MODE_COMMUNICATE;				/* CAN 模式：正常通信模式 */
	can_base_struct.ttc_enable = FALSE;						/* CAN 时间触发模式（时间戳）：关闭 */
	can_base_struct.aebo_enable = TRUE;						/* 自动退出离线功能：开启 */
	can_base_struct.aed_enable = TRUE;						/* 自动退出睡眠功能：开启 */
	can_base_struct.prsf_enable = FALSE;					/* 禁止自动重传：关闭（即开启自动重传—同 CAN 标准协议） */
	can_base_struct.mdrsel_selection = CAN_DISCARDING_FIRST_RECEIVED;		/* 报文溢出丢弃规则：丢弃之前收到的报文，保留最新收到的报文 */
	can_base_struct.mmssr_selection = CAN_SENDING_BY_ID;								/* 报文发送优先级：根据 ID（ID 小的先发送） */
	can_base_init(CAN1, &can_base_struct);

		/* can 波特率配置 120MHZ*/
		//这个数字也不是随便配都可以的,采样率要在75左右,与st有部分不一样，rsaw_size的值不管是多少都认为是1，用来稳定采样率
		can_baudrate_struct.baudrate_div = 15;
		can_baudrate_struct.rsaw_size = CAN_RSAW_2TQ;
		can_baudrate_struct.bts1_size = CAN_BTS1_5TQ;
		can_baudrate_struct.bts2_size = CAN_BTS2_2TQ;
		can_baudrate_set(CAN1, &can_baudrate_struct);

	/* can filter init */
	can_filter_init_struct.filter_activate_enable = TRUE;							/* 使能该过滤器 */
	can_filter_init_struct.filter_mode = CAN_FILTER_MODE_ID_MASK;			/* 过滤器模式：掩码模式 */
	can_filter_init_struct.filter_fifo = CAN_FILTER_FIFO0;						//选择FIFO0还是FIFO1
	can_filter_init_struct.filter_number = 0;													/* 使用哪个过滤器组（0~27）：0 */
	can_filter_init_struct.filter_bit = CAN_FILTER_32BIT;							//位宽设置
	can_filter_init_struct.filter_id_high = 0;
	can_filter_init_struct.filter_id_low = 0;
	can_filter_init_struct.filter_mask_high = 0;
	can_filter_init_struct.filter_mask_low = 0;
	can_filter_init(CAN1, &can_filter_init_struct);

	/* can interrupt config */
	nvic_irq_enable(CAN1_SE_IRQn, 0x01, 0x00);			//中断优先级配置及使能：CAN1 状态变化/错误中断
	nvic_irq_enable(USBFS_L_CAN1_RX0_IRQn, 0x01, 0x00);	//中断优先级配置及使能：CAN1 FIFO0 接收中断
	can_interrupt_enable(CAN1, CAN_RF0MIEN_INT, TRUE);	//can1 FIFO0 非空中断使能

	//    /* error interrupt enable */
	can_interrupt_enable(CAN1, CAN_ETRIEN_INT, TRUE);		//错误类型记录中断使能
	can_interrupt_enable(CAN1, CAN_EOIEN_INT, TRUE);		//can1 错误中断使能
}
#if CAN1_SE_ENABLE
// can1 interrupt function se
void CAN1_SE_IRQHandler(void)
{
  __IO uint32_t err_index = 0;
  if(can_flag_get(CAN1,CAN_ETR_FLAG) != RESET)
  {
    err_index = CAN1->ests & 0x70;
    can_flag_clear(CAN1, CAN_ETR_FLAG);
    /* error type is stuff error */
    if(err_index == 0x00000010)
    {
      /* when stuff error occur: in order to ensure communication normally,
      user must restart can or send a frame of highest priority message here */
    }
  }
}
#endif
/****************************************************************************CAN1初始化*****************************************************************/
/****************************************************************************CAN1初始化*****************************************************************/
/****************************************************************************CAN1初始化*****************************************************************/









/*************************************************************************CAN2初始化*************************************************************************/
/*************************************************************************CAN2初始化*************************************************************************/
/*************************************************************************CAN2初始化*************************************************************************/
void CAN2_Init(void)
{
	gpio_init_type       gpio_init_struct;
	can_base_type        can_base_struct;
	can_baudrate_type    can_baudrate_struct;
	can_filter_init_type can_filter_init_struct;

	/* 使能 CAN 时钟 */
	crm_periph_clock_enable(CRM_CAN2_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_CAN1_PERIPH_CLOCK, TRUE);


		/***************************************************** 使用CAN2的PB12,PB13引脚 **********************************************************/
		crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);//唤醒时钟
		crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE);//外设复用功能开启

		gpio_default_para_init(&gpio_init_struct);
		/* can tx pin */
		gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
		gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;//推挽输出
		gpio_init_struct.gpio_mode = GPIO_MODE_MUX;//复用模式
		gpio_init_struct.gpio_pins = GPIO_PINS_13;
		gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
		gpio_init(GPIOB, &gpio_init_struct);
		/* can rx pin */
		gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
		gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;//输入
		gpio_init_struct.gpio_pins = GPIO_PINS_12;
		gpio_init_struct.gpio_pull = GPIO_PULL_UP;
		gpio_init(GPIOB, &gpio_init_struct);
		/***************************************************** 使用CAN1的PB12,PB13引脚 **********************************************************/


	/* can 基础配置 */
	can_default_para_init(&can_base_struct);; /* 初始化 CAN 基础配置结构体  */
	can_base_struct.mode_selection = CAN_MODE_COMMUNICATE;/* CAN 模式：正常通信模式 */
	can_base_struct.ttc_enable = FALSE;/* CAN 时间触发模式（时间戳）：关闭 */
	can_base_struct.aebo_enable = TRUE;/* 自动退出离线功能：开启 */
	can_base_struct.aed_enable = TRUE;/* 自动退出睡眠功能：开启 */
	can_base_struct.prsf_enable = FALSE;/* 禁止自动重传：关闭（即开启自动重传—同 CAN 标准协议） */
	can_base_struct.mdrsel_selection = CAN_DISCARDING_FIRST_RECEIVED;/* 报文溢出丢弃规则：丢弃之前收到的报文，保留最新收到的报文 */
	can_base_struct.mmssr_selection = CAN_SENDING_BY_ID;/* 报文发送优先级：根据 ID（ID 小的先发送） */
	can_base_init(CAN2, &can_base_struct);

		/* can 波特率配置 120MHZ*/
		//这个数字也不是随便配都可以的,采样率要在75左右,与st有部分不一样，rsaw_size的值不管是多少都认为是1，用来稳定采样率
		can_baudrate_struct.baudrate_div = 15;
		can_baudrate_struct.rsaw_size = CAN_RSAW_2TQ;
		can_baudrate_struct.bts1_size = CAN_BTS1_5TQ;
		can_baudrate_struct.bts2_size = CAN_BTS2_2TQ;
		can_baudrate_set(CAN2, &can_baudrate_struct);

	/* can filter init */
	can_filter_init_struct.filter_activate_enable = TRUE;/* 使能该过滤器 */
	can_filter_init_struct.filter_mode = CAN_FILTER_MODE_ID_MASK;/* 过滤器模式：掩码模式 */
	can_filter_init_struct.filter_fifo = CAN_FILTER_FIFO1;//选择FIFO0还是FIFO1
	can_filter_init_struct.filter_number = 0;/* 使用哪个过滤器组（0~27）：0 */
	can_filter_init_struct.filter_bit = CAN_FILTER_32BIT;//位宽设置
	can_filter_init_struct.filter_id_high = 0;
	can_filter_init_struct.filter_id_low = 0;
	can_filter_init_struct.filter_mask_high = 0;
	can_filter_init_struct.filter_mask_low = 0;
	can_filter_init(CAN2, &can_filter_init_struct);

	//	/* can interrupt config */
	nvic_irq_enable(CAN2_SE_IRQn, 0x00, 0x00);			//中断优先级配置及使能：CAN1 状态变化/错误中断
	nvic_irq_enable(CAN2_RX1_IRQn, 0x00, 0x00);	//中断优先级配置及使能：CAN2 FIFO0 接收中断
	can_interrupt_enable(CAN2, CAN_RF1MIEN_INT, TRUE);	//can2 FIFO0 非空中断使能
}
#if CAN2_SE_ENABLE
// can1 interrupt function se
void CAN2_SE_IRQHandler(void)
{
  __IO uint32_t err_index = 0;
  if(can_flag_get(CAN2,CAN_ETR_FLAG) != RESET)
  {
    err_index = CAN2->ests & 0x70;
    can_flag_clear(CAN2, CAN_ETR_FLAG);
    /* error type is stuff error */
    if(err_index == 0x00000010)
    {
      /* when stuff error occur: in order to ensure communication normally,
      user must restart can or send a frame of highest priority message here */
    }
  }
}
#endif
/*************************************************************************CAN2初始化*************************************************************************/
/*************************************************************************CAN2初始化*************************************************************************/
/*************************************************************************CAN2初始化*************************************************************************/



/*****************************CANx中断***********************************/
//CAN1中断服务函数	
void USBFS_L_CAN1_RX0_IRQHandler(void)
{
    can_rx_message_type rx_message_struct1;
    if(can_flag_get(CAN1,CAN_RF0MN_FLAG) != RESET)//CAN_RF0MN_FLAG（FIFO0非空标志） 和CAN_RF1MN_FLAG（FIFO1非空标志） 是软件自定义的标志，因此不存在清除操作。
    {
        can_flag_clear(CAN1,CAN_RF0FF_FLAG);//清除邮箱内容（腾位置）
        can_message_receive(CAN1, CAN_RX_FIFO0, &rx_message_struct1);
			if(rx_message_struct1.standard_id >= CAN_3508Moto1_ID && rx_message_struct1.standard_id <= CAN_3508Moto8_ID)
			{
        DJI_CanReceiveMsg(&rx_message_struct1);
			}
			else
			{
				DMPower_RX(&rx_message_struct1);
			}
			
//			if(rx_message_struct1.id_type == CAN_ID_EXTENDED)
//			{
//			  VESC_RX(&rx_message_struct1);
//			}
		//	OID_AbsEncoder_Process(&rx_message_struct1);
    }
}

//CAN2中断服务函数	
void CAN2_RX1_IRQHandler(void)
{
    can_rx_message_type rx_message_struct2;

    if(can_flag_get(CAN2,CAN_RF1MN_FLAG) != RESET)//CAN_RF0MN_FLAG（FIFO0非空标志） 和CAN_RF1MN_FLAG（FIFO1非空标志） 是软件自定义的标志，因此不存在清除操作。
    {
			can_flag_clear(CAN2,CAN_RF1FF_FLAG);//清除邮箱内容（腾位置）
			can_message_receive(CAN2, CAN_RX_FIFO1, &rx_message_struct2);

			
        DJI_CanReceiveMsg(&rx_message_struct2);
			
			//VESC_RX(&rx_message_struct2);
			
			//DMA_Printf(UART5,"werwe\n");
			//DMA_Printf(USART1,"111\n");
			//OID_AbsEncoder_Process(&rx_message_struct2);
    }
}
/*****************************CANx中断***********************************/
