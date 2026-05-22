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

#include "smtc_hal_spi.h"
#include "smtc_hal_dbg_trace.h"

/* ================= GPIO DEFINITIONS ================= */
/* CHANGE THESE TO MATCH CubeMX NAMES */

#define MCP3551_CS_PORT     MCP3551CS_GPIO_Port
#define MCP3551_CS_PIN      MCP3551CS_Pin

#define MCP3551_DRDY_PORT	MCP3551_DRDY_GPIO_Port
#define MCP3551_DRDY_PIN    MCP3551_DRDY_Pin

#define CS_DELAY_US         50

//extern SPI_HandleTypeDef hspi1;
//#define MCP3551_SPI   hspi1

extern SPI_HandleTypeDef hspi3;
#define MCP3551_SPI   hspi3

//extern SPI_HandleTypeDef* hal_spi_get_handle(uint32_t id);
//#define MCP3551_SPI  (*hal_spi_get_handle(3))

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


// functions for changing SPI speed for sx1262 and mcp3551 //

//static void spi_slow_for_mcp(void)
//{
//    // Disable SPI, change prescaler, re-enable
//    __HAL_SPI_DISABLE(&hspi1);
//    MODIFY_REG(hspi1.Instance->CFG1, SPI_CFG1_MBR_Msk, SPI_BAUDRATEPRESCALER_32);
//    __HAL_SPI_ENABLE(&hspi1);
//}
//
//static void spi_fast_for_sx1262(void)
//{
//    __HAL_SPI_DISABLE(&hspi1);
//    MODIFY_REG(hspi1.Instance->CFG1, SPI_CFG1_MBR_Msk, SPI_BAUDRATEPRESCALER_8);
//    __HAL_SPI_ENABLE(&hspi1);
//}

/* ================= ADC READ ================= */

int32_t mcp3551_read(void)
{
    uint8_t rxBuffer[3];

//    uint8_t rxBuffer[3] = {0xFF, 0xFF, 0xFF};  // pre-fill to distinguish "real 0" from "no data"


//    SMTC_HAL_TRACE_INFO("MISO before CS: %d\n",
//        HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_11));
//
//    cs_low();
//
//    SMTC_HAL_TRACE_INFO("MISO after CS low: %d\n",
//        HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_11));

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

//    HAL_StatusTypeDef rc = HAL_SPI_Receive(&MCP3551_SPI, rxBuffer, 3, HAL_MAX_DELAY);
//    SMTC_HAL_TRACE_INFO("SPI3 rc=%d RAW: %02X %02X %02X\n", rc, rxBuffer[0], rxBuffer[1], rxBuffer[2]);
//
//    cs_high();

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

//int32_t mcp3551_read(void)
//{
//
//	HAL_GPIO_WritePin(SX1262_NSS_GPIO_Port, SX1262_NSS_Pin, GPIO_PIN_SET);
//
//    cs_low();
//
//    if (!mcp3551_data_rdy()) {
//        cs_high();
//    	HAL_GPIO_WritePin(SX1262_NSS_GPIO_Port, SX1262_NSS_Pin, GPIO_PIN_RESET);
//
//        return INT32_MIN;
//    }
//
//    // Clock out 3 bytes using LBM's SPI function
//    uint8_t b0 = (uint8_t)hal_spi_in_out(SPI1_ID, 0x00);
//    uint8_t b1 = (uint8_t)hal_spi_in_out(SPI1_ID, 0x00);
//    uint8_t b2 = (uint8_t)hal_spi_in_out(SPI1_ID, 0x00);
//
//    cs_high();
//	HAL_GPIO_WritePin(SX1262_NSS_GPIO_Port, SX1262_NSS_Pin, GPIO_PIN_RESET);
//
//
//    SMTC_HAL_TRACE_INFO("RAW: %02X %02X %02X\n", b0, b1, b2);
//
//
//    uint32_t raw24 = ((uint32_t)b0 << 16) |
//                     ((uint32_t)b1 << 8)  |
//                     b2;
//
//    if (raw24 & 0x00C00000U)
//        return INT32_MIN;
//
//    int32_t code = raw24 & 0x003FFFFF;
//    if (code & 0x00200000)
//        code |= 0xFFC00000;
//
//    return code;
//}

/// debug read
//int32_t mcp3551_read(void)
//{
////	mcp3551_bitbang_test();
//
//
//	SMTC_HAL_TRACE_INFO("SX1262 NSS = %d (should be 1)\n",
//	    HAL_GPIO_ReadPin(SX1262_NSS_GPIO_Port, SX1262_NSS_Pin));
//
//    cs_low();
//
//    bool rdy = mcp3551_data_rdy();
//    SMTC_HAL_TRACE_INFO("DRDY pin state: %d (1=ready)\n", rdy);
//
//    if (!rdy) {
//        cs_high();
//        return INT32_MIN;
//    }
//
//    uint8_t b0 = (uint8_t)hal_spi_in_out(SPI1_ID, 0x00);
//    uint8_t b1 = (uint8_t)hal_spi_in_out(SPI1_ID, 0x00);
//    uint8_t b2 = (uint8_t)hal_spi_in_out(SPI1_ID, 0x00);
//
//    SMTC_HAL_TRACE_INFO("SPI bytes: %02X %02X %02X\n", b0, b1, b2);
//
//    cs_high();
//
//    // Also check: is MISO stuck low?
//    // After CS high, MCP3551 releases MISO — it should float high
//    delay_us(100);
//    bool miso_after = HAL_GPIO_ReadPin(MCP3551_DRDY_PORT, MCP3551_DRDY_PIN);
//    SMTC_HAL_TRACE_INFO("MISO after CS high: %d (should be 1)\n", miso_after);
//
//    uint32_t raw24 = ((uint32_t)b0 << 16) |
//                     ((uint32_t)b1 << 8)  |
//                     b2;
//
//    if (raw24 & 0x00C00000U)
//        return INT32_MIN;
//
//    int32_t code = raw24 & 0x003FFFFF;
//    if (code & 0x00200000)
//        code |= 0xFFC00000;
//
//    return code;
//}

// Add this as a one-time test before calibration
//void mcp3551_bitbang_test(void)
//{
//    // Temporarily take PA5 (SCK) and PA6 (MISO) out of AF mode
//    GPIO_InitTypeDef gpio = {0};
//
//    // SCK as output
//    gpio.Pin = GPIO_PIN_5;
//    gpio.Mode = GPIO_MODE_OUTPUT_PP;
//    gpio.Pull = GPIO_NOPULL;
//    gpio.Speed = GPIO_SPEED_FREQ_LOW;
//    HAL_GPIO_Init(GPIOA, &gpio);
//
//    // MISO as input with pull-up
//    gpio.Pin = GPIO_PIN_6;
//    gpio.Mode = GPIO_MODE_INPUT;
//    gpio.Pull = GPIO_PULLUP;
//    HAL_GPIO_Init(GPIOA, &gpio);
//
//    // Read MISO before anything
//    SMTC_HAL_TRACE_INFO("MISO before CS low: %d\n",
//        HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6));
//
//    // Assert CS
//    HAL_GPIO_WritePin(MCP3551CS_GPIO_Port, MCP3551CS_Pin, GPIO_PIN_RESET);
//    HAL_Delay(1);
//
//    SMTC_HAL_TRACE_INFO("MISO after CS low (DRDY): %d\n",
//        HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6));
//
//    // Bitbang 24 clocks and read MISO
//    uint32_t data = 0;
//    for (int i = 23; i >= 0; i--)
//    {
//        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
//        delay_us(10);
//        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6))
//            data |= (1UL << i);
//        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
//        delay_us(10);
//    }
//
//    // Release CS
//    HAL_GPIO_WritePin(MCP3551CS_GPIO_Port, MCP3551CS_Pin, GPIO_PIN_SET);
//
//    SMTC_HAL_TRACE_INFO("Bitbang raw: 0x%06X\n", data);
//    SMTC_HAL_TRACE_INFO("MISO after CS high: %d\n",
//        HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6));
//
//    // IMPORTANT: re-init SPI pins back to AF mode for SX1262
//    gpio.Pin = GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
//    gpio.Mode = GPIO_MODE_AF_PP;
//    gpio.Alternate = GPIO_AF5_SPI1;
//    gpio.Pull = GPIO_NOPULL;
//    HAL_GPIO_Init(GPIOA, &gpio);
//}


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
