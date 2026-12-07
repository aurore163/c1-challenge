#include <ad7190.h>
#include <spi.h>
#include "at32f403a_407_spi.h"

static spi_type *AD7190_SPI;
static gpio_type *AD7190_SPI_CS_GPIO;
static uint16_t AD7190_SPI_CS_PIN;
extern unsigned int system_core_clock;
#define AD7190_MAX_CODE         16777215.0

#define OPA_RES_R1              6800
#define OPA_RES_R2              2000
#define REFERENCE_VOLTAGE       3297
#define AD7190_CONVERSION_TIMEOUT_MS 10U
#define AD7190_SPI_DELAY_US     5
#define AD7190_RDY_POLL_STEP_US 50U

static u8 AD7190_CommandByte(u8 reg, u8 write_read, u8 series_read)
{
    return (u8)((reg << 3) | (write_read << 6) | (series_read << 2));
}

static void AD7190_SoftDelayUs(uint32_t us)
{
    volatile uint32_t loops_per_us;

    loops_per_us = system_core_clock / 8000000U;
    if(loops_per_us == 0U)
    {
        loops_per_us = 1U;
    }

    while(us-- > 0U)
    {
        volatile uint32_t loops = loops_per_us;
        while(loops-- > 0U)
        {
            __NOP();
        }
    }
}

static void AD7190_SoftDelayMs(uint32_t ms)
{
    while(ms-- > 0U)
    {
        AD7190_SoftDelayUs(1000U);
    }
}

static void AD7190_BusDelay(void)
{
    AD7190_SoftDelayUs(AD7190_SPI_DELAY_US);
}

static void AD7190_Select(void)
{
    AD7190_BusDelay();
    gpio_bits_reset(AD7190_SPI_CS_GPIO, AD7190_SPI_CS_PIN);
    AD7190_BusDelay();
}

static void AD7190_Deselect(void)
{
    AD7190_BusDelay();
    gpio_bits_set(AD7190_SPI_CS_GPIO, AD7190_SPI_CS_PIN);
    AD7190_BusDelay();
}

static u8 AD7190_SpiRw(u8 data)
{
    u8 ret = 0;

    AD7190_BusDelay();
    spi_i2s_data_transmit(AD7190_SPI, data);
    while(spi_i2s_flag_get(AD7190_SPI, SPI_I2S_RDBF_FLAG) == RESET);
    ret = (u8)spi_i2s_data_receive(AD7190_SPI);
    while(spi_i2s_flag_get(AD7190_SPI, SPI_I2S_BF_FLAG) != RESET);
    AD7190_BusDelay();

    return ret;
}

static crm_periph_clock_type AD7190_GpioClockFromPort(gpio_type *port)
{
    if(port == GPIOA) return CRM_GPIOA_PERIPH_CLOCK;
    if(port == GPIOB) return CRM_GPIOB_PERIPH_CLOCK;
    if(port == GPIOC) return CRM_GPIOC_PERIPH_CLOCK;
    if(port == GPIOD) return CRM_GPIOD_PERIPH_CLOCK;
    return CRM_GPIOE_PERIPH_CLOCK;
}

static void AD7190_CsPinInit(gpio_type *port, uint16_t pin)
{
    gpio_init_type gpio_init_struct;

    crm_periph_clock_enable(AD7190_GpioClockFromPort(port), TRUE);
    gpio_default_para_init(&gpio_init_struct);
    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;
    gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
    gpio_init_struct.gpio_pins = pin;
    gpio_init_struct.gpio_pull = GPIO_PULL_UP;
    gpio_init(port, &gpio_init_struct);
}

static void AD7190_SpiInitLikeAt32(spi_type *SPIx)
{
    spi_init_type spi_init_struct;

    spi_i2s_reset(SPIx);
    spi_default_para_init(&spi_init_struct);
    spi_init_struct.transmission_mode = SPI_TRANSMIT_FULL_DUPLEX;
    spi_init_struct.master_slave_mode = SPI_MODE_MASTER;
    spi_init_struct.mclk_freq_division = SPI_MCLK_DIV_1024;
    spi_init_struct.first_bit_transmission = SPI_FIRST_BIT_MSB;
    spi_init_struct.frame_bit_num = SPI_FRAME_8BIT;
    spi_init_struct.clock_polarity = SPI_CLOCK_POLARITY_HIGH;
    spi_init_struct.clock_phase = SPI_CLOCK_PHASE_2EDGE;
    spi_init_struct.cs_mode_selection = SPI_CS_SOFTWARE_MODE;
    spi_init(SPIx, &spi_init_struct);
    spi_software_cs_internal_level_set(SPIx, SPI_SWCS_INTERNAL_LEVEL_HIGHT);
    spi_enable(SPIx, TRUE);
    AD7190_BusDelay();
}

static void AD7190_BusRecover(void)
{
    if(AD7190_SPI == 0)
    {
        return;
    }

    if(AD7190_SPI == SPI1)
    {
        SPI1_Init();
    }
    else if(AD7190_SPI == SPI4)
    {
        SPI4_Init();
    }

    AD7190_SpiInitLikeAt32(AD7190_SPI);
    AD7190_CsPinInit(AD7190_SPI_CS_GPIO, AD7190_SPI_CS_PIN);
    AD7190_Deselect();
}

static u8 IdReg(void)
{
    u8 id;

    AD7190_BusRecover();

    AD7190_Select();
    AD7190_SpiRw(AD7190_CommandByte(AD7190_REG_ID, AD7190_READ, 0));
    id = AD7190_SpiRw(0xFF);
    AD7190_Deselect();

    return id;
}

u8 AD7190_ReadId(void)
{
    return IdReg();
}

u8 AD7190_RW_1Byte(u8 data)
{
    u8 ret;

    AD7190_Select();
    ret = AD7190_SpiRw(data);
    AD7190_Deselect();

    return ret;
}

u32 AD7190_RW_3Byte(u32 data)
{
    u32 buf = 0;

    AD7190_Select();
    buf = (u32)AD7190_SpiRw((data >> 16) & 0xFF) << 16;
    buf |= (u32)AD7190_SpiRw((data >> 8) & 0xFF) << 8;
    buf |= (u32)AD7190_SpiRw(data & 0xFF);
    AD7190_Deselect();

    return buf;
}

void AD7190_Reset(void)
{
    u8 i;

    AD7190_Select();
    for(i = 0; i < 6; i++)
    {
        AD7190_SpiRw(0xFF);
    }
    AD7190_Deselect();

    AD7190_SoftDelayMs(1U);
}

u8 StaReg(void)
{
    u8 sta;

    AD7190_Select();
    AD7190_SpiRw(AD7190_CommandByte(AD7190_REG_STAT, AD7190_READ, 0));
    sta = AD7190_SpiRw(0xFF);
    AD7190_Deselect();

    return sta;
}

void ComReg(u8 reg, u8 write_read, u8 series_read)
{
    AD7190_RW_1Byte(AD7190_CommandByte(reg, write_read, series_read));
}

u32 ModReg(u8 write_read, u8 mode, u8 dat_sta, u8 clk, u8 sinc3, u8 enpar, u8 single, u8 rej60, u16 fs)
{
    u32 data = 0;
    u32 tx = 0;
    u32 rx = 0;

    data |= ((u32)mode & 0x7) << 21;
    data |= ((u32)dat_sta & 0x1) << 20;
    data |= ((u32)clk & 0x3) << 18;
    data |= ((u32)sinc3 & 0x1) << 15;
    data |= ((u32)enpar & 0x1) << 13;
    data |= ((u32)single & 0x1) << 11;
    data |= ((u32)rej60 & 0x1) << 10;
    data |= (u32)(fs & 0x03FF);
    tx = (write_read == AD7190_READ) ? 0xFFFFFFUL : data;

    AD7190_Select();
    AD7190_SpiRw(AD7190_CommandByte(AD7190_REG_MODE, write_read, 0));
    rx = (u32)AD7190_SpiRw((tx >> 16) & 0xFF) << 16;
    rx |= (u32)AD7190_SpiRw((tx >> 8) & 0xFF) << 8;
    rx |= (u32)AD7190_SpiRw(tx & 0xFF);
    AD7190_Deselect();

    return rx;
}

u32 ConReg(u8 write_read, u8 chop, u8 refsel, u8 ch, u8 burn, u8 refdet, u8 buf, u8 unipolar, u8 gain)
{
    u32 data = 0;
    u32 tx = 0;
    u32 rx = 0;

    data |= ((u32)chop & 0x1) << 23;
    data |= ((u32)refsel & 0x1) << 20;
    data |= ((u32)ch & 0xFF) << 8;
    data |= ((u32)burn & 0x1) << 7;
    data |= ((u32)refdet & 0x1) << 6;
    data |= ((u32)buf & 0x1) << 4;
    data |= ((u32)unipolar & 0x1) << 3;
    data |= (u32)(gain & 0x7);
    tx = (write_read == AD7190_READ) ? 0xFFFFFFUL : data;

    AD7190_Select();
    AD7190_SpiRw(AD7190_CommandByte(AD7190_REG_CONF, write_read, 0));
    rx = (u32)AD7190_SpiRw((tx >> 16) & 0xFF) << 16;
    rx |= (u32)AD7190_SpiRw((tx >> 8) & 0xFF) << 8;
    rx |= (u32)AD7190_SpiRw(tx & 0xFF);
    AD7190_Deselect();

    return rx;
}

u8 DatReg(u32 *buf, u8 condition)
{
    u8 ch = 0xFF;

    AD7190_Select();
    AD7190_SpiRw(AD7190_CommandByte(AD7190_REG_DATA, AD7190_READ, 0));
    *buf = (u32)AD7190_SpiRw(0xFF) << 16;
    *buf |= (u32)AD7190_SpiRw(0xFF) << 8;
    *buf |= (u32)AD7190_SpiRw(0xFF);

    if(condition)
    {
        condition = AD7190_SpiRw(0xFF);
        if((condition & 0x80) == 0)
        {
            ch = condition & 0x07;
        }
    }

    AD7190_Deselect();

    return ch;
}


void AD7190_Init(spi_type *SPIx, gpio_type *cs_port, uint16_t cs_pin, u8 ch_mask)
{
    AD7190_SPI = SPIx;
    AD7190_SPI_CS_GPIO = cs_port;
    AD7190_SPI_CS_PIN = cs_pin;

    AD7190_CsPinInit(cs_port, cs_pin);
    AD7190_Deselect();

    if(SPIx == SPI1)
    {
        SPI1_Init();
        AD7190_SpiInitLikeAt32(SPI1);
    }
    else if(SPIx == SPI4)
    {
        SPI4_Init();
        AD7190_SpiInitLikeAt32(SPI4);
    }
    else
    {
        AD7190_SpiInitLikeAt32(SPIx);
    }
    AD7190_SoftDelayMs(2U);

    AD7190_Reset();
    ConReg(AD7190_WRITH, 1, 0, ch_mask, 0, 0, 1, 1, 0);
    ModReg(AD7190_WRITH, AD7190_DM_CON, 1, 2, 0, 0, 0, 1, 5);
    AD7190_WaitReady(100);
}

u8 AD7190_Check(void)
{
    u8 id = IdReg();

    if((id & 0x0F) == 0x04)
    {
        return id;
    }

    return 0;
}

u8 AD7190_ADC(double *adc)
{
    u8 ch;
    u32 buf;

    AD7190_BusRecover();

    if(adc == 0)
    {
        return 0xFF;
    }

    if(!AD7190_WaitReady(AD7190_CONVERSION_TIMEOUT_MS))
    {
        return 0xFF;
    }

    ch = DatReg(&buf, 1);
    *adc = (double)buf * REFERENCE_VOLTAGE * OPA_RES_R1 / OPA_RES_R2 / AD7190_MAX_CODE / 1000.0 - 0.77;

    return ch;
}

u8 AD7190_ADC_Channel(u8 ch_mask, double *adc)
{
    u8 ch;
    u32 buf;

    AD7190_BusRecover();

    if(adc == 0)
    {
        return 0xFF;
    }

    ConReg(AD7190_WRITH, 1, 0, ch_mask, 0, 0, 1, 1, 0);

    if(!AD7190_WaitReady(AD7190_CONVERSION_TIMEOUT_MS))
    {
        return 0xFF;
    }

    ch = DatReg(&buf, 1);
    *adc = (double)buf * REFERENCE_VOLTAGE * OPA_RES_R1 / OPA_RES_R2 / AD7190_MAX_CODE / 1000.0 - 0.77;

    return ch;
}

u8 AD7190_RDY(void)
{
    return (StaReg() & 0x80) == 0;
}

u8 AD7190_WaitReady(u16 timeout_ms)
{
    uint32_t remaining_us = (uint32_t)timeout_ms * 1000U;

    while(remaining_us > 0U)
    {
        if(AD7190_RDY())
        {
            return 1;
        }

        AD7190_SoftDelayUs(AD7190_RDY_POLL_STEP_US);
        if(remaining_us > AD7190_RDY_POLL_STEP_US)
        {
            remaining_us -= AD7190_RDY_POLL_STEP_US;
        }
        else
        {
            remaining_us = 0U;
        }
    }

    return 0;
}
