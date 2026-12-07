#ifndef __AD7190_H
#define __AD7190_H

#include "at32f403a_407.h"
#include <stdint.h>
#define AD7190_WRITH            0
#define AD7190_READ             1

/* register address */
#define AD7190_REG_COMM         0
#define AD7190_REG_STAT         0
#define AD7190_REG_MODE         1
#define AD7190_REG_CONF         2
#define AD7190_REG_DATA         3
#define AD7190_REG_ID           4
#define AD7190_REG_GPOCON       5
#define AD7190_REG_OFFSET       6
#define AD7190_REG_FULLSCALE    7

/* mode register */
#define AD7190_DM_CON           0
#define AD7190_DM_SIN           1
#define AD7190_DM_IDL           2
#define AD7190_DM_ECO           3
#define AD7190_DM_INS_ZER       4
#define AD7190_DM_INS_FUL       5
#define AD7190_DM_SYS_ZER       6
#define AD7190_DM_SYS_FUL       7

/* channel select bits, see AD7190 datasheet Table 20 */
#define AD7190_CH0              (1 << 0)
#define AD7190_CH1              (1 << 1)
#define AD7190_CH2              (1 << 2)
#define AD7190_CH3              (1 << 3)
#define AD7190_CH4              (1 << 4)
#define AD7190_CH5              (1 << 5)
#define AD7190_CH6              (1 << 6)
#define AD7190_CH7              (1 << 7)

/* pseudo differential inputs */
#define AD7190_CH_AIN1_AINCOM   AD7190_CH4
#define AD7190_CH_AIN2_AINCOM   AD7190_CH5
#define AD7190_CH_AIN3_AINCOM   AD7190_CH6
#define AD7190_CH_AIN4_AINCOM   AD7190_CH7

u8 AD7190_RW_1Byte(u8 data);
u32 AD7190_RW_3Byte(u32 data);
void AD7190_Reset(void);
u8 StaReg(void);
void ComReg(u8 reg, u8 write_read, u8 series_read);
u32 ModReg(u8 write_read, u8 mode, u8 dat_sta, u8 clk, u8 sinc3, u8 enpar, u8 single, u8 rej60, u16 fs);
u32 ConReg(u8 write_read, u8 chop, u8 refsel, u8 ch, u8 burn, u8 refdet, u8 buf, u8 unipolar, u8 gain);
u8 DatReg(u32 *data, u8 condition);
void AD7190_Init(spi_type *SPIx, gpio_type *cs_port, uint16_t cs_pin, u8 ch_mask);
u8 AD7190_ReadId(void);
u8 AD7190_Check(void);
u8 AD7190_ADC(double *adc);
u8 AD7190_ADC_Channel(u8 ch_mask, double *adc);
u8 AD7190_RDY(void);
u8 AD7190_WaitReady(u16 timeout_ms);

#endif
