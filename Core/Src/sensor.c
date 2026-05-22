/*
 * sensor.c
 *
 *  Created on: Dec 11, 2025
 *      Author: RnD-Evteam1
 */

/**
 * @file sensor_driver.c
 * @brief Implementation of sensor driver for STM32
 *
 * This file needs to be completed with your hardware-specific code.
 * The structure is based on your Renesas sensor.c implementation.
 *
 * TODO: Port the following from your Renesas code:
 * 1. GPIO pin mappings
 * 2. SPI communication with MCP3551
 * 3. Resistor network control
 * 4. ADC reading and averaging
 * 5. Calibration algorithm
 * 6. Leak detection logic
 * 7. Battery voltage reading
 */

#include "main.h"
#include "sensor.h"
#include <math.h>
#include <string.h>

/* ========================================================================== */
/*                         Hardware Configuration                             */
/* ========================================================================== */

// TODO: Define your STM32 pin mappings based on your schematic
// Example (adjust to your actual hardware):

#if 0  // Set to 1 when you have real hardware definitions
#include "stm32l4xx_hal.h"

// SPI for MCP3551
extern SPI_HandleTypeDef hspi1;
#define MCP3551_SPI_HANDLE  hspi1

// GPIO definitions (adjust to your hardware)
#define MCP3551_CS_PORT         GPIOA
#define MCP3551_CS_PIN          GPIO_PIN_4
#define VSW_PORT                GPIOB
#define VSW_PIN                 GPIO_PIN_0
#define EN_MX1_PORT             GPIOB
#define EN_MX1_PIN              GPIO_PIN_1
#define EN_MX2_PORT             GPIOB
#define EN_MX2_PIN              GPIO_PIN_2

// Resistor network pins (7 resistors: 33k, 68k, 100k, 300k, 1M, 2M, 4.7M)
static const struct {
    GPIO_TypeDef* port;
    uint16_t pin;
} resistor_pins[] = {
    { GPIOC, GPIO_PIN_0 },  // 33k
    { GPIOC, GPIO_PIN_1 },  // 68k
    { GPIOC, GPIO_PIN_2 },  // 100k
    { GPIOC, GPIO_PIN_3 },  // 300k
    { GPIOC, GPIO_PIN_4 },  // 1M
    { GPIOC, GPIO_PIN_5 },  // 2M
    { GPIOC, GPIO_PIN_6 },  // 4.7M
};

#endif  // Hardware definitions

/* ========================================================================== */
/*                         Constants (from your sensor.c)                     */
/* ========================================================================== */
//ADC_HandleTypeDef hadc1;
//uint16_t adc1_buffer[ADC_BUF_LEN];


//#define ADC_OVERSAMPLE_COUNT  1024
//
//static volatile uint16_t adc_buffer[ADC_OVERSAMPLE_COUNT];
//static volatile uint8_t  adc_done = 0;



typedef struct {
    GPIO_TypeDef* port;
    uint16_t pin;
} gpio_pin_t;

const gpio_pin_t pin_map[] = {
    { RESISTOR_NETWORK_CHANNEL_0_GPIO_Port, RESISTOR_NETWORK_CHANNEL_0_Pin },
    { RESISTOR_NETWORK_CHANNEL_1_GPIO_Port, RESISTOR_NETWORK_CHANNEL_1_Pin },
    { RESISTOR_NETWORK_CHANNEL_2_GPIO_Port, RESISTOR_NETWORK_CHANNEL_2_Pin },
    { RESISTOR_NETWORK_CHANNEL_3_GPIO_Port, RESISTOR_NETWORK_CHANNEL_3_Pin },
    { RESISTOR_NETWORK_CHANNEL_4_GPIO_Port, RESISTOR_NETWORK_CHANNEL_4_Pin },
    { RESISTOR_NETWORK_CHANNEL_5_GPIO_Port, RESISTOR_NETWORK_CHANNEL_5_Pin },
    { RESISTOR_NETWORK_CHANNEL_6_GPIO_Port, RESISTOR_NETWORK_CHANNEL_6_Pin }

};

// Resistor values (ohms)
static const double resistor_ohms[] = {
    33000.0, 68000.0, 100000.0, 300000.0, 1000000.0, 2000000.0, 4700000.0
};

static const char* resistor_names[] = {
    "33k", "68k", "100k", "300k", "1M", "2M", "4.7M"
};

static const int num_resistors = sizeof(resistor_ohms) / sizeof(resistor_ohms[0]);

// Rref lookup table
typedef struct {
    uint16_t mask;
    double ohms;
} rref_entry_t;

static const rref_entry_t rref_table[] = {
    { 0b1000000, 4700000.0 },   // 4.7M
    { 0b0100000, 2000000.0 },   // 2M
    { 0b0010000, 1000000.0 },   // 1M
    { 0b0110000, 666666.7 },    // 2M || 1M
    { 0b0001000, 300000.0 },    // 300k
    { 0b0111000, 198172.9 },    // 2M || 1M || 300k
    { 0b0000100, 100000.0 },    // 100k
    { 0b0000010, 68000.0 },     // 68k
    { 0b0000001, 33000.0 },     // 33k
    { 0b1111111, 16651.4 },     // All parallel
};

static const int num_rref_entries = sizeof(rref_table) / sizeof(rref_table[0]);

// ADC parameters
//static const double full_scale = 1048575.0;  // MCP3551 20-bit
static const float full_scale = 16383.0;  // ADC1 14-bit


static const int sample_count = 8;           // Samples to average
static const unsigned long settle_ms = 200;  // Settling time after mask change
static const float target_norm = 0.50;      // Target 50% of full scale
static const double tol_norm = 0.10;         // ±10% tolerance

// Calibration storage (per sensor)
static uint16_t calibration_mask[12] = {0};
static double calibration_baseline[12] = {0};

static uint16_t saved_mask = 0;
static double saved_baseline = 0;

/* ========================================================================== */
/*                         Low-Level Hardware Functions                       */
/* ========================================================================== */

//void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
//{
//    if (hadc->Instance == ADC1)
//    {
//        HAL_TIM_Base_Stop(&htim2);   // stop triggering
//        adc_done = 1;
//    }
//}

static void clear_all_pins(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    for (int i = 0; i < num_resistors; ++i)
    {
        GPIO_InitStruct.Pin = pin_map[i].pin;
        HAL_GPIO_Init(pin_map[i].port, &GPIO_InitStruct);
    }
}

//static double compute_parallel_ohms(uint16_t mask)
//{
//  double inv_sum = 0.0;
//
//  for (int i = 0; i < num_resistors; ++i)
//  {
//    if (mask & (1U << i))
//    {
//      inv_sum += 1.0 / resistor_ohms[i];
//    }
//  }
//  return (inv_sum > 0.0) ? (1.0 / inv_sum) : 0.0;
//}

static float compute_parallel_ohms(uint16_t mask)
{
  double inv_sum = 0.0;

  for (int i = 0; i < num_resistors; ++i)
  {
    if (mask & (1U << i))
    {
      inv_sum += 1.0 / resistor_ohms[i];
    }
  }
  return (inv_sum > 0.0) ? (1.0 / inv_sum) : 0.0;
}

static void print_mask(uint16_t mask)
{
    printf("{ ");

    for (int i = 0; i < num_resistors; ++i)
    {
        if (mask & (1u << i))
        {
            printf("%s ", resistor_names[i]);
        }
    }

    printf("}\r\n");
}

/**
 * @brief Set resistor network mask
 * @param mask Bitmask of resistors to enable (bit i = resistor i)
 */
static void set_resistor_mask(uint16_t mask)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // TODO: Port from your Renesas code
    for(int i = 0; i < num_resistors; ++i)
    {
        const bool enable = (mask & (1u << i)) != 0u;
        GPIO_TypeDef* port = pin_map[i].port;
        uint16_t pin       = pin_map[i].pin;


        if (enable)
        {
            /* Configure as output, then drive HIGH */
            GPIO_InitStruct.Pin   = pin;
            GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
            GPIO_InitStruct.Pull  = GPIO_NOPULL;
            GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
            HAL_GPIO_Init(port, &GPIO_InitStruct);

            /* Drive HIGH */
            HAL_GPIO_WritePin(port, pin, GPIO_PIN_SET);
//            printf("Resistor %d: ON\r\r\n", i);
        }
        else
        {
            /* Configure as input (high-Z) */
            GPIO_InitStruct.Pin  = pin;
            GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
            GPIO_InitStruct.Pull = GPIO_NOPULL;
            HAL_GPIO_Init(port, &GPIO_InitStruct);
        }
    }
}

/**
 * @brief Select multiplexer channel for sensor
 * @param id Sensor ID (0-11)
 */
static void select_mux_channel(uint8_t id)
{
    // TODO: Port from your Renesas code
    // Your code switches between EN_MX1 and EN_MX2 at sensor 4

    if (id < 4) {
        // Use MX1
        // HAL_GPIO_WritePin(EN_MX1_PORT, EN_MX1_PIN, GPIO_PIN_RESET);
        // HAL_GPIO_WritePin(EN_MX2_PORT, EN_MX2_PIN, GPIO_PIN_SET);
    } else {
        // Use MX2
        // HAL_GPIO_WritePin(EN_MX1_PORT, EN_MX1_PIN, GPIO_PIN_SET);
        // HAL_GPIO_WritePin(EN_MX2_PORT, EN_MX2_PIN, GPIO_PIN_RESET);
    }

    printf("Selected MUX channel for sensor %d\r\n", id);
}

/**
 * @brief Read MCP3551 ADC via SPI
 * @return 20-bit ADC code (or negative on error)
 */
//static int32_t mcp3551_read(void)
//{
//    // TODO: Port from your Renesas MCP3551 driver
//    // 1. Wait for MISO to go low (data ready)
//    // 2. Read 3 bytes via SPI
//    // 3. Combine into 20-bit value
//    // 4. Check for overrange/underrange
//
//    #if 0  // Example code - adjust to your implementation
//    uint8_t rx_buf[3];
//
//    // Wait for data ready (MISO low)
//    // ...
//
//    // Read 3 bytes
//    HAL_GPIO_WritePin(MCP3551_CS_PORT, MCP3551_CS_PIN, GPIO_PIN_RESET);
//    HAL_SPI_Receive(&MCP3551_SPI_HANDLE, rx_buf, 3, 100);
//    HAL_GPIO_WritePin(MCP3551_CS_PORT, MCP3551_CS_PIN, GPIO_PIN_SET);
//
//    // Combine bytes
//    int32_t code = ((uint32_t)rx_buf[0] << 16) |
//                   ((uint32_t)rx_buf[1] << 8) |
//                   rx_buf[2];
//
//    // Check sign extension and overrange
//    // ...
//
//    return code;
//    #endif
//
//    // Stub: return mid-scale value
//    return (int32_t)(full_scale / 2.0);
//}

/**
 * @brief Read and average multiple ADC samples
 * @return Averaged ADC code
 */
//static double read_adc_average(int samples)
//{
//    const uint32_t poll_delay_ms = 2u;
//    const uint32_t timeout_ms    = 2000u;
//
//    if (samples <= 0)
//    {
//        samples = sample_count;
//    }
//
//    double   sum = 0.0;
//    int      got = 0;
//    uint32_t waited_ms = 0u;
//
//    while ((got < samples) && (waited_ms <= timeout_ms))
//    {
//        int32_t code = mcp3551_read();
//
//
//
//
//        if (code != INT32_MIN)
//        {
//            /* Valid conversion */
//#if defined(CONFIG_DEBUG_SENSOR_ADC_RAW)
//            int32_t adc_mV = mcp3551_mV(code, 3480);
//            printf("ADC: %ld, mV: %ld\r\n", code, adc_mV);
//#endif
////            printf("ADC: %ld\r\n", code);
//            sum += (double)code;
//            ++got;
//        }
//        else
//        {
//            /* Not ready yet — back off */
//            HAL_Delay(poll_delay_ms);
//            waited_ms += poll_delay_ms;
//        }
//    }
//
//    return (got > 0) ? (sum / (double)got) : 0.0;
//}

//static int32_t adc1_read(void)
//{
//    const int      OVERSAMPLE  = 64;        // 64 samples → +3 bits effective
//    const uint32_t TIMEOUT_MS  = 100;
//
//    uint64_t sum = 0;
//
//    for (int i = 0; i < OVERSAMPLE; i++)
//    {
//        HAL_ADC_Start(&hadc1);
//
//        if (HAL_ADC_PollForConversion(&hadc1, TIMEOUT_MS) != HAL_OK)
//        {
//            HAL_ADC_Stop(&hadc1);
//            return INT32_MIN;
//        }
//
//        sum += HAL_ADC_GetValue(&hadc1);
//        HAL_ADC_Stop(&hadc1);
//
//        HAL_Delay(1);
//    }
//
//    uint32_t averaged = (uint32_t)(sum / OVERSAMPLE);
//
//    /* Scale 14-bit (0..16383) → 20-bit (0..1048575) to match MCP3551 full_scale */
//    int32_t code = (int32_t)(averaged << 6);   // 14 + 6 = 20-bit
//
//    return code;
//}

int32_t adc1_read(void)
{
    const int      OVERSAMPLE = 64;
    const uint32_t TIMEOUT_MS = 100;

    uint64_t sum = 0;

    for (int i = 0; i < OVERSAMPLE; i++)
    {
        HAL_StatusTypeDef start_status = HAL_ADC_Start(&hadc1);
        if (start_status != HAL_OK)
        {
            printf("ADC Start failed i=%d status=%d\r\n", i, start_status);
            HAL_ADC_Stop(&hadc1);
            HAL_Delay(1);
            continue;
        }

        HAL_StatusTypeDef poll_status = HAL_ADC_PollForConversion(&hadc1, TIMEOUT_MS);
        if (poll_status != HAL_OK)
        {
            printf("ADC Poll failed i=%d status=%d\r\n", i, poll_status);
            HAL_ADC_Stop(&hadc1);
            HAL_Delay(1);
            continue;
        }

        uint32_t val = HAL_ADC_GetValue(&hadc1);
//        printf("ADC sample[%d] = %lu\r\n", i, val);  // ← does this change?

        sum += val;
        HAL_ADC_Stop(&hadc1);
        HAL_Delay(1);
    }

    uint32_t averaged = (uint32_t)(sum / OVERSAMPLE);
    int32_t  code     = (int32_t)(averaged << 6);

    printf("ADC averaged=%lu code=%ld\r\n", averaged, code);

    return code;
}

//static double read_adc_average(int samples)
//{
//    if (samples <= 0) samples = sample_count;
//
//    double   sum = 0.0;
//    int      got = 0;
//    uint32_t waited_ms = 0u;
//
//    while ((got < samples) && (waited_ms <= 2000u))
//    {
//        int32_t code = adc1_read();
//
////        HAL_StatusTypeDef start_status = HAL_ADC_Start(&hadc1);
////
////        HAL_StatusTypeDef poll_status = HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
////
////
////        uint32_t code = HAL_ADC_GetValue(&hadc1);
//
//        if (code != INT32_MIN)
//        {
//            sum += (double)code;
//            ++got;
//        }
//        else
//        {
//            HAL_Delay(2);
//            waited_ms += 2;
//        }
//    }
//
//    return (got > 0) ? (sum / (double)got) : 0.0;
//}

//static float read_adc_average(int samples)
//{
//    if (samples <= 0) samples = sample_count;
//
//    float sum = 0.0;
//    int    got = 0;
//
//    HAL_ADC_Stop(&hadc1);  // ensure clean state
//
//    for (int i = 0; i < samples; i++)
//    {
//        if (HAL_ADC_Start(&hadc1) != HAL_OK)
//        {
//            HAL_ADC_Stop(&hadc1);
//            HAL_Delay(2);
//            continue;
//        }
//
//        if (HAL_ADC_PollForConversion(&hadc1, 100) != HAL_OK)
//        {
//            HAL_ADC_Stop(&hadc1);
//            HAL_Delay(2);
//            continue;
//        }
//
//
//        sum += (float)HAL_ADC_GetValue(&hadc1);
//        got++;
//
//        HAL_ADC_Stop(&hadc1);
//        HAL_Delay(1);
//    }
//
//    return (got > 0) ? (sum / (float)got) : 0.0;
//}

//static float read_adc_oversample(void)
//{
//    adc_done = 0;
//
//    // Start ADC with DMA — will fill buffer as TIM2 triggers each conversion
//    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buffer, ADC_OVERSAMPLE_COUNT);
//
//    // Start timer — each update event triggers one ADC conversion
//    HAL_TIM_Base_Start(&htim2);
//
//    // Wait for DMA to complete (1024 × 97.6μs ≈ 100ms)
//    uint32_t timeout = HAL_GetTick() + 200;
//    while (!adc_done)
//    {
//        if (HAL_GetTick() > timeout)
//        {
//            HAL_TIM_Base_Stop(&htim2);
//            HAL_ADC_Stop_DMA(&hadc1);
//            printf("ADC oversample timeout!\r\n");
//            return 0.0;
//        }
//    }
//
//    // Sum all 1024 samples
//    uint64_t sum = 0;
//    for (int i = 0; i < ADC_OVERSAMPLE_COUNT; i++)
//    {
//        sum += adc_buffer[i];
//    }
//
//    printf("ADC OVERSAMPLE SUM = %.3f\r\n", (double)sum);
//
//    // Average: still 14-bit range (0..16383)
//    float averaged = (float)sum / (float)ADC_OVERSAMPLE_COUNT;
//
//    return averaged;
//}



/**
 * @brief Calculate equivalent parallel resistance for a mask
 */
static double calculate_rref_equivalent(uint16_t mask)
{
    double inv_sum = 0.0;

    for (int i = 0; i < num_resistors; i++)
    {
        if (mask & (1 << i))
        {
            inv_sum += 1.0 / resistor_ohms[i];
        }
    }

    if (inv_sum == 0.0)
        return 0.0;

    return 1.0 / inv_sum;
}

/* ========================================================================== */
/*                         Public Interface Implementation                    */
/* ========================================================================== */

void sensor_hw_init(void)
{
    // TODO: Port from your start_per() and sensor initialization code

    SMTC_HAL_TRACE_INFO("Initializing sensor hardware...\r\n");

    // 1. Initialize SPI for MCP3551
    //    MX_SPI1_Init() or similar

    // 2. Initialize GPIO pins
    //    Configure all resistor network pins as outputs
    //    Configure MUX control pins
    //    Configure ADC control pins (VSW, CS)

    // 3. Power on ADC
    //    HAL_GPIO_WritePin(VSW_PORT, VSW_PIN, GPIO_PIN_SET);
    //    HAL_GPIO_WritePin(MCP3551_CS_PORT, MCP3551_CS_PIN, GPIO_PIN_SET);

    // 4. Start PWM if needed (for your inverter voltage circuit)
    //    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);

    SMTC_HAL_TRACE_INFO("Sensor hardware initialized\r\n");
}

void sensor_hw_deinit(void)
{
    // TODO: Port from your power-down code

    SMTC_HAL_TRACE_INFO("Deinitializing sensor hardware...\r\n");

    // 1. Stop PWM
    //    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);

    // 2. Power down ADC
    //    HAL_GPIO_WritePin(MCP3551_CS_PORT, MCP3551_CS_PIN, GPIO_PIN_RESET);
    //    HAL_GPIO_WritePin(VSW_PORT, VSW_PIN, GPIO_PIN_RESET);

    // 3. Set all pins to low power state

    SMTC_HAL_TRACE_INFO("Sensor hardware powered down\r\n");
}

bool sensor_adaptive_select(uint8_t id)
{

//    uint8_t mux_channel = 0;
//
//    if (id < 4)
//        mux_channel = id + 4;   // sensors on channels 4–7
//    else
//        mux_channel = id - 4;
//
//    mux_select_channel(mux_channel);

    /* ============================= */
    /* 1) Try saved mask (IGNORED)   */
    /* ============================= */

    // EEPROM intentionally ignored
    // Force skip to search phase

    clear_all_pins();
    HAL_Delay(50);

    /* ============================= */
    /* 2) Search lookup table        */
    /* ============================= */

    uint16_t best_mask = 0u;
    double   best_diff = 1e9;
    double   best_norm = 0.0;

    for (int i = 0; i < num_rref_entries; ++i)
    {
        const uint16_t mask = rref_table[i].mask;

        set_resistor_mask(mask);
        HAL_Delay(settle_ms);

//        double raw  = read_adc_average(8);
//        double norm = raw / full_scale;
//        double diff = fabs(norm - target_norm);
//
//        double rref = compute_parallel_ohms(mask);
//
//        /* Divider equation:
//           Rx = (raw * Rref) / (FS - raw) */
//        double rx = 0.0;
//        if ((raw > 0.0) && (raw < full_scale) && (rref > 0.0))
//        {
//            rx = (raw * rref) / (full_scale - raw);
//        }

        //testing
        float raw  = read_adc_average(8);
//        float raw = read_adc_oversample();

        float norm = raw / full_scale;
        float diff = fabs(norm - target_norm);

        float rref = compute_parallel_ohms(mask);

        /* Divider equation:
           Rx = (raw * Rref) / (FS - raw) */

        float rx = 0.0;
        if ((raw > 0.0) && (raw < full_scale) && (rref > 0.0))
        {
            rx = (raw * rref) / (full_scale - raw);
        }



//        /* 10k ID resistor detection */
//        if (rx < 150000.0)
//        {
//            printf("10k ID resistor detected at sensor %u -> stopping\r\n", id);
//
//            clear_all_pins();
//            HAL_Delay(2000);
//
//            return false;   // signal end
//        }

        printf("Tried ");
        print_mask(mask);
        printf(" => Rref=%.1f, norm=%.6f\r\n",
               rref_table[i].ohms,
               norm);

        printf("raw=%.0f, full_scale=%.0f, norm=%.6f\r\n", raw, full_scale, norm);

        if (diff < best_diff)
        {
            best_diff = diff;
            best_mask = mask;
            best_norm = norm;
        }

        clear_all_pins();
    }

    /* ============================= */
    /* 3) Apply best mask            */
    /* ============================= */

    set_resistor_mask(best_mask);

    printf("=== Selected best ===\r\n");
    print_mask(best_mask);
    printf(" S%u Rref=%.1f, norm=%.6f\r\n",
           id,
           compute_parallel_ohms(best_mask),
           best_norm);

    // EEPROM save intentionally removed
    saved_mask = best_mask;
    saved_baseline = best_norm;

    return true;
}

leak_data_t sensor_measurement_loop(uint8_t id)
{
    leak_data_t result = {0};

//    // Select MUX channel
//    uint8_t mux_channel;
//    if (id < 4)
//        mux_channel = id + 4;   // sensors on channels 4-7
//    else
//        mux_channel = id - 4;
//
//    mux_select_channel(mux_channel);

    // Load and apply resistor mask
    clear_all_pins();
    uint16_t mask = saved_mask;
    set_resistor_mask(mask);
    printf("Loaded mask: ");
    print_mask(mask);


    // Settle time (replace low power mode with simple delay for now)
    HAL_Delay(50);

    static int current_alarm_level = 0;


    // Acquire ADC reading
//    double raw  = read_adc_average(8);
//    double norm = raw / full_scale;
//
//    // Compute Rref from mask
//    double rref = compute_parallel_ohms(mask);
//
//    // Compute Rx using divider equation: Rx = (raw * Rref) / (FS - raw)
//    double rx = 0.0;
//    if ((raw > 0.0) && (raw < full_scale) && (rref > 0.0))
//    {
//        rx = (raw * rref) / (full_scale - raw);
//    }

    //testing
    float raw  = read_adc_average(8);
//    float raw = read_adc_oversample();

    float norm = raw / full_scale;

    float rref = compute_parallel_ohms(mask);

    /* Divider equation:
       Rx = (raw * Rref) / (FS - raw) */

    float rx = 0.0;
    if ((raw > 0.0) && (raw < full_scale) && (rref > 0.0))
    {
        rx = (raw * rref) / (full_scale - raw);
    }


    // Load baseline and compute difference
    double baseline = saved_baseline;
    double diff = 0.0;
    int new_level = 0;

    if (baseline > 0.0)
    {
        double delta = fabs(norm - baseline);
        diff = (delta / baseline) * 100.0;
    }

    // Determine leak level
    if ((norm > 0.98) || (norm < 0.02))
    {
        // Sensor fault - shorted or open
        new_level = 11;
    }
    else
    {
        // Leak levels by % difference
        if      (diff < 10.0)  new_level = 0;
        else if (diff < 13.5)  new_level = 1;
        else if (diff < 17.0)  new_level = 2;
        else if (diff < 20.5)  new_level = 3;
        else if (diff < 24.0)  new_level = 4;
        else if (diff < 27.5)  new_level = 5;
        else if (diff < 31.0)  new_level = 6;
        else if (diff < 34.5)  new_level = 7;
        else if (diff < 38.0)  new_level = 8;
        else if (diff < 41.5)  new_level = 9;
        else                   new_level = 10;
    }

    // Determine status from level
    enum leak_status_t status = leak_status_normal;
    if (new_level == 11)
    {
        status = (norm > 0.98) ? leak_status_trouble_break : leak_status_trouble_short;
    }
    else if (new_level == 0)
    {
        status = leak_status_normal;
    }
    else
    {
        status = leak_status_leak;
    }

    // Update tracking
    if (new_level != current_alarm_level)
    {
        current_alarm_level = new_level;
    }

    // Debug output
    printf("Meas raw=%.1f, norm=%.6f, Rref=%.1f, Rx=%.1f\r\n",
           raw, norm, rref, rx);
    printf("baseline=%.6f, diff=%.2f%%, level=%d, status=%d\r\n",
           baseline, diff, current_alarm_level, (int)status);

    // Pack result
    result.status   = status;
    result.leak_level    = (uint8_t)current_alarm_level;
    result.rx       = (float)rx;

    clear_all_pins();
    return result;
}

double battery_measurement_loop(uint8_t b_id)
{
    // TODO: Port from your battery_measurement_loop() function
    // This probably uses a different MUX channel to read battery voltage

    if (b_id >= 3)
        return 0.0;

    printf("Reading battery %d\r\n", b_id);

    // TODO:
    // 1. Select battery MUX channel
    // 2. Read ADC
    // 3. Convert to voltage

    // Stub: return typical value
    return 3.6;  // Volts
}
