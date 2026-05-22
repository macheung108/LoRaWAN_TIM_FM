/*
 * sensor.h
 *
 *  Created on: Dec 11, 2025
 *      Author: RnD-Evteam1
 */

#ifndef INC_SENSOR_H_
#define INC_SENSOR_H_

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                            Data Structures                                 */
/* ========================================================================== */
//extern ADC_HandleTypeDef hadc1;
//extern TIM_HandleTypeDef htim2;

double read_sensor(int s);

/**
 * @enum leak_status_t
 * @brief Result of a measurement/leak evaluation cycle
 */
typedef enum __attribute__((packed)) leak_status_t
{
    leak_status_normal = 0,          /**< Normal condition, no leak */
    leak_status_leak,                /**< Leak detected */
    leak_status_trouble_break,       /**< Open circuit / broken wiring */
    leak_status_trouble_short,       /**< Short circuit */
    leak_status_calibrating          /**< Calibration in progress */
};

/**
 * @struct leak_data_t
 * @brief Container for leak evaluation results
 */
typedef struct __attribute__((packed)) leak_data_t
{

    enum leak_status_t status;

    /**
     * @brief Leak severity level
     *  - 0    : No leak (diff < 10%)
     *  - 1-9  : Leak levels by % difference bands
     *  - 10   : Severe leak (diff >= 41.5%)
     *  - 11   : Sensor fault (open/short)
     */
    uint8_t leak_level;

    /**
     * @brief Calculated resistance value (ohms)
     */
    double rx;
} leak_data_t;

/* ========================================================================== */
/*                            Hardware Init/Deinit                            */
/* ========================================================================== */

/**
 * @brief Initialize sensor hardware (ADC, SPI, GPIOs, etc.)
 *
 * This function should:
 * - Initialize SPI for MCP3551
 * - Initialize GPIO for resistor network control
 * - Initialize GPIO for multiplexer control
 * - Power on ADC and sensors
 */
void sensor_hw_init(void);

/**
 * @brief Deinitialize sensor hardware to save power
 *
 * This function should:
 * - Power down ADC
 * - Disable peripherals
 * - Set GPIOs to low-power state
 */
void sensor_hw_deinit(void);

void sensor_gpio_init(void);

/* ========================================================================== */
/*                            Calibration                                     */
/* ========================================================================== */

/**
 * @brief Run adaptive algorithm to select best Rref combination for a sensor
 *
 * This function:
 * - Selects appropriate multiplexer channel
 * - Tries different resistor network combinations
 * - Finds combination that gets ADC reading close to 50% of full-scale
 * - Saves calibration to EEPROM/flash
 *
 * @param id Sensor ID (0-11)
 * @return true if calibration successful, false if failed
 *
 * @note This is ported from your sensor_adaptive_select() function
 */
bool sensor_adaptive_select(uint8_t id);

/* ========================================================================== */
/*                            Measurement                                     */
/* ========================================================================== */

/**
 * @brief Perform one measurement cycle and report leak status
 *
 * This function:
 * - Selects appropriate multiplexer channel
 * - Reads and averages MCP3551 ADC codes
 * - Computes normalized value, effective Rref, and derived Rx
 * - Evaluates leak condition based on thresholds
 * - Returns leak status and severity level
 *
 * @param id Sensor ID (0-11)
 * @return leak_data_t structure containing leak level and Rx value
 *
 * @note This is ported from your sensor_measurement_loop() function
 */
leak_data_t sensor_measurement_loop(uint8_t id);

/**
 * @brief Read battery voltage
 *
 * @param b_id Battery cell ID (0-2)
 * @return Voltage in volts
 *
 * @note This is ported from your battery_measurement_loop() function
 */
double battery_measurement_loop(uint8_t b_id);

/* ========================================================================== */
/*                       STM32 HAL Implementation Notes                       */
/* ========================================================================== */

/*
 * PORT MAPPING GUIDE:
 *
 * Your Renesas code uses these peripherals:
 *
 * 1. SPI (SCI_SPI) for MCP3551:
 *    - Renesas: R_SCI_SPI_Open(&g_spi0_ctrl, &g_spi0_cfg)
 *    - STM32:   MX_SPI1_Init() or HAL_SPI_Init(&hspi1)
 *    - Read:    HAL_SPI_Receive(&hspi1, buffer, size, timeout)
 *
 * 2. GPIO for resistor network control (7 pins):
 *    - Renesas: R_IOPORT_PinWrite(&g_ioport_ctrl, RESISTOR_NETWORK_CHANNEL_X, level)
 *    - STM32:   HAL_GPIO_WritePin(GPIOx, GPIO_PIN_x, state)
 *    - Define your pin mapping in sensor_driver.c
 *
 * 3. GPIO for multiplexer control (EN_MX1, EN_MX2):
 *    - Renesas: R_IOPORT_PinWrite(&g_ioport_ctrl, EN_MX1, level)
 *    - STM32:   HAL_GPIO_WritePin(GPIOx, GPIO_PIN_x, state)
 *
 * 4. GPIO for ADC control (VSW, MCP3551CS):
 *    - Renesas: R_IOPORT_PinWrite(&g_ioport_ctrl, VSW, level)
 *    - STM32:   HAL_GPIO_WritePin(GPIOx, GPIO_PIN_x, state)
 *
 * 5. Timer/PWM:
 *    - Renesas: R_AGT_Start(&g_timer0_ctrl)
 *    - STM32:   HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1)
 *
 * 6. I2C for EEPROM (optional):
 *    - Renesas: R_IIC_MASTER_Open(&g_i2c_master0_ctrl, &g_i2c_master0_cfg)
 *    - STM32:   HAL_I2C_Init(&hi2c1)
 *    - Or use internal flash instead
 *
 * 7. Delays:
 *    - Renesas: R_BSP_SoftwareDelay(200, BSP_DELAY_UNITS_MILLISECONDS)
 *    - STM32:   smtc_modem_hal_mcu_delay_ms(200) or HAL_Delay(200)
 *
 * EXAMPLE PIN MAPPING (adjust to your actual hardware):
 *
 * // In sensor_driver.c:
 * #define MCP3551_CS_PORT         GPIOA
 * #define MCP3551_CS_PIN          GPIO_PIN_4
 * #define VSW_PORT                GPIOB
 * #define VSW_PIN                 GPIO_PIN_0
 * #define EN_MX1_PORT             GPIOB
 * #define EN_MX1_PIN              GPIO_PIN_1
 * #define EN_MX2_PORT             GPIOB
 * #define EN_MX2_PIN              GPIO_PIN_2
 * #define RESISTOR_0_PORT         GPIOC
 * #define RESISTOR_0_PIN          GPIO_PIN_0
 * // ... etc for all 7 resistor pins
 */

#ifdef __cplusplus
}
#endif

#endif /* INC_SENSOR_H_ */
