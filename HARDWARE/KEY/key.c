#include "at32f403a_407_conf.h"
#include "key.h"
#include "delay.h"
#include "main.h"

/*********************** 主控板上的按键 **********************************/
void KEY_Init(void)
{
  gpio_init_type gpio_init_struct;

  /* enable the button clock */
	crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);

  /* set default parameter */
  gpio_default_para_init(&gpio_init_struct);

  /* configure button pin as input with pull-up/pull-down */
  gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
  gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
  gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;
  gpio_init_struct.gpio_pins = GPIO_PINS_3;
  gpio_init_struct.gpio_pull = GPIO_PULL_DOWN;
  gpio_init(GPIOC, &gpio_init_struct);
}

//按键处理函数
//返回按键值
//mode:0,不支持连续按;1,支持连续按;
//0，没有任何按键按下
//1，KEY0按下
//2，KEY1按下
//4，WKUP按下 WK_UP
//注意此函数有响应优先级,KEY0>KEY1>WK_UP!!
u8 KEY_Scan(u8 mode)
{
	static u8 key_up=1;//按键按松开标志
	if(mode)key_up=1;  //支持连按		  
	if(key_up&&(KEY2==0))
	{
		vTaskDelay(5);//去抖动 
		key_up=0;
		 if(KEY2==0)return KEY2_PRES;
	}else if(KEY2==1)key_up=1; 	    
 	return 0;// 无按键按下
}
/*********************** 主控板上的按键 **********************************/


//



/*********************** 机构上的按键 **********************************/
void microKey_Init(void)  	//微动开关初始化
{
  gpio_init_type gpio_init_struct;
	crm_periph_clock_enable(CRM_GPIOE_PERIPH_CLOCK, TRUE);
  gpio_default_para_init(&gpio_init_struct);

  /* configure button pin as input with pull-up/pull-down */
  gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
  gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
  gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;
  gpio_init_struct.gpio_pins = GPIO_PINS_2;
  gpio_init_struct.gpio_pull = GPIO_PULL_UP;
  gpio_init(GPIOE, &gpio_init_struct);
}
//按键处理函数
//返回按键值
//mode:0,不支持连续按;1,支持连续按;
//0，没有任何按键按下
//1，KEY0按下
//2，KEY1按下
//4，WKUP按下 WK_UP
//注意此函数有响应优先级,KEY0>KEY1>WK_UP!!
u8 microKey_Scan(u8 mode)
{
	static u8 key_up=1;//按键按松开标志
	if(mode)key_up=1;  //支持连按		  
	if(key_up && (microKey1==0 ))
	{
		vTaskDelay(5);//去抖动 
		key_up=0;
		
		if(microKey1 == 0) return microKey1_PRES;
	}else if(microKey1==1)key_up=1; 	    
 	return 0;// 无按键按下
}


void ray_sensor_Init(void)
{
	gpio_init_type gpio_init_struct;
	crm_periph_clock_enable(CRM_GPIOE_PERIPH_CLOCK, TRUE);
  gpio_default_para_init(&gpio_init_struct);

  /* configure button pin as input with pull-up/pull-down */
  gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
  gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
  gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;
  gpio_init_struct.gpio_pins = GPIO_PINS_11;
  gpio_init_struct.gpio_pull = GPIO_PULL_DOWN;
  gpio_init(GPIOD, &gpio_init_struct);
	
	
	
	
	
	
	
	
	
}	

u8 ray_sensor_Scan(u8 mode)
{
	static u8 key_up=1;//按键按松开标志
	if(mode)key_up=1;  //支持连按		  
	if(key_up && (ray_sensor==1))
	{
		vTaskDelay(5);//去抖动 
		key_up=0;
		
		if(ray_sensor == 1) return ray_sensor_PRES;
	}else if(ray_sensor==0)key_up=1; 	    
 	return 0;// 无按键按下
}



void GPIOx_set(gpio_type *gpio_x,uint32_t pins)
{
	gpio_x->scr = pins;
}
void GPIOx_reset(gpio_type *gpio_x,uint32_t pins)
{
	gpio_x->clr = pins;
}
void claw_Init(void)
{
	gpio_init_type gpio_init_struct;
	crm_periph_clock_enable(CRM_GPIOE_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
  gpio_default_para_init(&gpio_init_struct);

  /* 初始化配置 */
  gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
  gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;
  gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
  gpio_init_struct.gpio_pins = GPIO_PINS_0;
  gpio_init_struct.gpio_pull = GPIO_PULL_UP;
  gpio_init(GPIOE, &gpio_init_struct);
	
  gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
  gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;
  gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
  gpio_init_struct.gpio_pins = GPIO_PINS_6;
  gpio_init_struct.gpio_pull = GPIO_PULL_UP;
  gpio_init(GPIOE, &gpio_init_struct);
}
void claw_catch(void)
{
		GPIOx_set(GPIOE,GPIO_PINS_0);  //在这个期间不允许夹取
}
void claw_put(void)
{
	GPIOx_reset(GPIOE,GPIO_PINS_0);
}

void send_open(void)
{
	GPIOx_set(GPIOE,GPIO_PINS_6);  //在这个期间不允许夹取
}
void send_close(void)
{
	GPIOx_reset(GPIOE,GPIO_PINS_6);
}

