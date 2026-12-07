#ifndef __KEY_H
#define __KEY_H

#include "at32f403a_407.h"


#define KEY2 		gpio_input_data_bit_read(GPIOC,GPIO_PINS_3) //PC3
#define KEY2_PRES	  3	//KEY1按下

#define ray_sensor		gpio_input_data_bit_read(GPIOD,GPIO_PINS_11) //PE1
#define microKey1 		gpio_input_data_bit_read(GPIOE,GPIO_PINS_2) //PE2

#define microKey1_PRES  	1	//microKey1  按下
#define ray_sensor_PRES	  5	//ray_sensor 按下

void KEY_Init(void);
u8 KEY_Scan(u8 mode);

void microKey_Init(void);
u8 microKey_Scan(u8 mode);

void ray_sensor_Init(void);
u8 ray_sensor_Scan(u8 mode);

void claw_Init(void);
void claw_catch(void);
void claw_put(void);
void send_open(void);
void send_close(void);

void GPIOx_set(gpio_type *gpio_x,uint32_t pins);
void GPIOx_reset(gpio_type *gpio_x,uint32_t pins);
#endif




