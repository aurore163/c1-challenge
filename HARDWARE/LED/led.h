#ifndef __LED_H
#define __LED_H

#include "at32f403a_407.h"

/****************************led define*****************************/

#define LED_NUM                          6


#define LED2_PIN                         GPIO_PINS_13
#define LED2_GPIO                        GPIOD
#define LED2_GPIO_CRM_CLK                CRM_GPIOD_PERIPH_CLOCK

#define LED3_PIN                         GPIO_PINS_14
#define LED3_GPIO                        GPIOD
#define LED3_GPIO_CRM_CLK                CRM_GPIOD_PERIPH_CLOCK

#define LED4_PIN                         GPIO_PINS_15
#define LED4_GPIO                        GPIOD
#define LED4_GPIO_CRM_CLK                CRM_GPIOD_PERIPH_CLOCK

#define LED5_PIN                         GPIO_PINS_8
#define LED5_GPIO                        GPIOC
#define LED5_GPIO_CRM_CLK                CRM_GPIOC_PERIPH_CLOCK

#define LED6_PIN                         GPIO_PINS_9
#define LED6_GPIO                        GPIOC
#define LED6_GPIO_CRM_CLK                CRM_GPIOC_PERIPH_CLOCK

#define LED7_PIN                         GPIO_PINS_8
#define LED7_GPIO                        GPIOA
#define LED7_GPIO_CRM_CLK                CRM_GPIOA_PERIPH_CLOCK


typedef enum
{
	LED2                                   = 0,
  LED3                                   = 1,
  LED4                                   = 2,
	LED5                                   = 3,
  LED6                                   = 4,
  LED7                                   = 5
} led_type;


/* led operation function */
void LED_Init(led_type led);
void LED_ON(led_type led);
void LED_OFF(led_type led);
void LED_TOGGLE(led_type led);


#endif


