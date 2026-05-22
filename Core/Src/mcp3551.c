/*
 * mcp3551.c
 *
 *  Created on: Jan 15, 2026
 *      Author: RnD-Evteam1
 */


#include "mcp3551.h"
#include "main.h"
#include <stdbool.h>
#include <limits.h>

/* ================= GPIO DEFINITIONS ================= */
/* CHANGE THESE TO MATCH CubeMX NAMES */

#define MCP3551_CS_PORT     MCP3551CS_GPIO_Port
#define MCP3551_CS_PIN      MCP3551CS_Pin

#define MCP3551_DRDY_PORT	MCP3551_DRDY_GPIO_Port
#define MCP3551_DRDY_PIN    MCP3551_DRDY_Pin

#define CS_DELAY_US         50

extern SPI_HandleTypeDef hspi1;
#define MCP3551_SPI   hspi1


/* ================= MICROSECOND DELAY ================= */
/* Uses DWT cycle counter */

static void delay_us(uint32_t us)
{
//    uint32_t start = DWT->CYCCNT;
//    uint32_t ticks = us * (SystemCoreClock / 1000000U);
//    while ((DWT->CYCCNT - start) < ticks);

	// for 4MHz clock
    for (volatile uint32_t i = 0; i < 200; i++)
    {
        __NOP();
    }
}

/* ================= CHIP SELECT ================= */

static void cs_low(void)
{
    delay_us(CS_DELAY_US);
    HAL_GPIO_WritePin(MCP3551_CS_PORT, MCP3551_CS_PIN, GPIO_PIN_RESET);
    delay_us(CS_DELAY_US);
}

static void cs_high(void)
{
    HAL_GPIO_WritePin(MCP3551_CS_PORT, MCP3551_CS_PIN, GPIO_PIN_SET);
    delay_us(CS_DELAY_US);
}

/* ================= DRDY CHECK ================= */
/* MCP3551 DRDY is ACTIVE LOW */

static inline bool mcp3551_data_rdy(void)
{
    return (HAL_GPIO_ReadPin(MCP3551_DRDY_PORT,
                             MCP3551_DRDY_PIN) == GPIO_PIN_RESET);
}

/* ================= ADC READ ================= */

int32_t mcp3551_read(void)
{
    uint8_t rxBuffer[3];

    cs_low();

    if (!mcp3551_data_rdy()){
    	cs_high();
    	return INT32_MIN;
    }


    /* 3) Read data */

    if (HAL_SPI_Receive(&MCP3551_SPI, rxBuffer, 3, HAL_MAX_DELAY) != HAL_OK)
    {
        cs_high();
        return INT32_MIN;
    }
    cs_high();

//    printf("RAW: %02X %02X %02X\r\n", rxBuffer[0], rxBuffer[1], rxBuffer[2]);


    /* 4) Assemble */
    uint32_t raw24 =
        ((uint32_t)rxBuffer[0] << 16) |
        ((uint32_t)rxBuffer[1] << 8)  |
        rxBuffer[2];

    /* 5) Check flags */
    if (raw24 & 0x00C00000U)   // OVH or OVL
        return INT32_MIN;

    /* 6) Extract 22-bit signed */
    int32_t code = raw24 & 0x003FFFFF;
    if (code & 0x00200000)
        code |= 0xFFC00000;

    return code;
}


/* ================= CONVERT TO mV ================= */

int32_t mcp3551_mV(int32_t adc_value, int32_t vref_mV)
{
    int64_t num = (int64_t)adc_value * vref_mV;

    /* Round to nearest */
    if (num >= 0)
        num += (1LL << 20);
    else
        num -= (1LL << 20);

    return (int32_t)(num / (1LL << 21));
}
