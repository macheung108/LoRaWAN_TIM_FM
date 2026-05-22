/*
 * ultrasonic.c
 *
 *  Created on: May 13, 2026
 *      Author: RnD-Evteam1
 */
#include "main.h"
#include "ultrasonic.h"

#include <math.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "smtc_hal_dbg_trace.h"

/* Desired output square wave frequency */
#define TARGET_OUT_FREQ   350000UL
//#define TARGET_OUT_FREQ   320000UL

/* System clock */
#define SYS_CLK           50000000UL

/* ADC/timer frequency needed */
#define TARGET_ADC_FREQ   (TARGET_OUT_FREQ * 6UL)

/* Timer ARR */
#define TIM2_ARR_VAL      ((SYS_CLK / TARGET_ADC_FREQ) - 1UL)

/* Actual frequencies */
#define ACTUAL_ADC_FS         (SYS_CLK / (TIM2_ARR_VAL + 1))     /* 2,083,333 */
#define ACTUAL_TX_FREQ        (ACTUAL_ADC_FS / 6)                 /* 347,222   */

/* ─────────────────────────── TX Config ────────────────────────────── */

#define NUM_TX_CYCLES         10U
#define NUM_TX_TOGGLES        (NUM_TX_CYCLES * 2U)                /* 20 */
#define SAMPLES_PER_TOGGLE    3U
#define TX_TOTAL_SAMPLES      (NUM_TX_TOGGLES * SAMPLES_PER_TOGGLE) /* 60 */

/* ─────────────────────────── ADC / DMA Config ─────────────────────── */

#define ADC_BUF_SIZE          2048U

/* ─────────────────────────── Goertzel Config ──────────────────────── */

#define GOERTZEL_K            6
#define GOERTZEL_N            36

/* Blanking: skip TX + ring-down */
#define BLANKING_US           200U
#define BLANKING_SAMPLES      ((ACTUAL_ADC_FS * BLANKING_US) / 1000000UL)
#define TOTAL_SKIP_SAMPLES    (TX_TOTAL_SAMPLES + BLANKING_SAMPLES)

#define DETECT_THRESHOLD      500000UL
#define SPEED_OF_SOUND_MM_S   343000UL
#define PING_INTERVAL_MS      50U

/* ──────────────────────────── Globals ──────────────────────────────── */

static uint16_t adc_buf[ADC_BUF_SIZE] __attribute__((aligned(4)));
static volatile bool     adc_done     = false;

extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim4;
extern ADC_HandleTypeDef hadc1;

/* ═══════════════════════════════════════════════════════════════════════
 *  TIM3 UPDATE ISR — count toggles, disable output after 20
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  TIM3 is clocked by TIM2 events (hardware, zero jitter).
 *  OC Toggle on CH1 flips PA8 automatically — we don't touch the pin.
 *  We just count and disable CH1 output after 20 toggles (10 cycles).
 *
 *  ISR runs at 694 kHz. At 50 MHz that's 72 CPU cycles between calls.
 *  Body is ~10 cycles — plenty of margin.
 */


/* ADC DMA complete */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (hadc->Instance == ADC1){
        adc_done = true;
        SMTC_HAL_TRACE_INFO("ADC Done\r\n");
    }



}

/* ═══════════════════════════════════════════════════════════════════════
 *  GOERTZEL — MULTIPLY-FREE (k=6, N=36, coeff=1)
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  coeff = 2·cos(2π·6/36) = 1
 *
 *  Inner loop:    s[n] = x[n] + s[n-1] - s[n-2]     (zero multiplies)
 *  End of block:  mag² = s1² + s2² - s1·s2           (3 multiplies)
 */

typedef struct {
    bool     detected;
    uint32_t block_index;
    uint32_t sample_offset;
    uint32_t magnitude_sq;
    uint32_t distance_mm;
    uint32_t tof_us;
} echo_result_t;

static echo_result_t Goertzel_Process(const uint16_t *buf,
                                       uint32_t num_samples,
                                       uint32_t threshold)
{
    echo_result_t result = { .detected = false };
    const int32_t adc_mid = 8192;

    uint32_t start_block  = (TOTAL_SKIP_SAMPLES + GOERTZEL_N - 1) / GOERTZEL_N;
    uint32_t total_blocks = num_samples / GOERTZEL_N;

    for (uint32_t blk = start_block; blk < total_blocks; blk++)
    {
        const uint16_t *p = &buf[blk * GOERTZEL_N];
        int32_t s1 = 0;
        int32_t s2 = 0;

        for (uint32_t i = 0; i < GOERTZEL_N; i++)
        {
            int32_t x  = (int32_t)p[i] - adc_mid;
            int32_t s0 = x + s1 - s2;
            s2 = s1;
            s1 = s0;
        }

        int32_t mag_sq = s1 * s1 + s2 * s2 - s1 * s2;

        if ((uint32_t)mag_sq > threshold)
        {
            uint32_t sample_idx = blk * GOERTZEL_N;

            result.detected      = true;
            result.block_index   = blk;
            result.sample_offset = sample_idx;
            result.magnitude_sq  = (uint32_t)mag_sq;

            result.tof_us = (uint32_t)(
                ((uint64_t)sample_idx * 1000000ULL) / ACTUAL_ADC_FS
            );

            result.distance_mm = (uint32_t)(
                ((uint64_t)sample_idx * SPEED_OF_SOUND_MM_S) / (2ULL * ACTUAL_ADC_FS)
            );

            return result;
        }
    }

    return result;
}

/* ═══════════════════════════════════════════════════════════════════════
 *  MAIN APPLICATION
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  Each measurement:
 *    1. Reset state
 *    2. Arm ADC + DMA (2048 samples)
 *    3. Re-enable TIM3 CH1 output, reset TIM3
 *    4. Start TIM2 → everything runs simultaneously:
 *         TIM2 update → ADC trigger (2.08 MHz)
 *         TIM2 update → clocks TIM3
 *         TIM3 OC toggle → PA8 at 347 kHz
 *         TIM3 ISR → disables CH1 after 20 toggles (10 cycles)
 *         ADC + DMA → keeps filling adc_buf until 2048 samples
 *    5. DMA complete interrupt
 *    6. Stop TIM2
 *    7. Goertzel on adc_buf
 *    8. Print result
 *    9. Wait 50 ms, repeat
 */

void UltrasonicApp_Run(void)
{
//    HAL_ADCEx_Calibration_Start(&hadc1, ADC_CALIB_OFFSET, ADC_SINGLE_ENDED);
//    GPIOB->BSRR = (uint32_t)GPIO_PIN_8 << 16U;

//    SMTC_HAL_TRACE_INFO("\r\n=== Ultrasonic Pulse-Echo ===\r\n");
//    SMTC_HAL_TRACE_INFO("ADC Fs:    %lu Hz\r\n", (uint32_t)ACTUAL_ADC_FS);
//    SMTC_HAL_TRACE_INFO("TX freq:   %lu Hz\r\n", (uint32_t)ACTUAL_TX_FREQ);
//    SMTC_HAL_TRACE_INFO("TX cycles: %u (%u toggles, %u ADC samples)\r\n",
//           NUM_TX_CYCLES, NUM_TX_TOGGLES, TX_TOTAL_SAMPLES);
//    SMTC_HAL_TRACE_INFO("DMA size:  %u samples\r\n", ADC_BUF_SIZE);
//    SMTC_HAL_TRACE_INFO("Skip:      %lu samples (TX + blanking)\r\n",
//           (uint32_t)TOTAL_SKIP_SAMPLES);
//    SMTC_HAL_TRACE_INFO("Blocks:    %u total, start at %lu\r\n",
//           ADC_BUF_SIZE / GOERTZEL_N,
//           (uint32_t)((TOTAL_SKIP_SAMPLES + GOERTZEL_N - 1) / GOERTZEL_N));
//    SMTC_HAL_TRACE_INFO("============================\r\n\r\n");


    // Force OC3 output to known low state
    TIM4->CCMR2 = (TIM4->CCMR2 & ~TIM_CCMR2_OC3M_Msk) | (0x04 << TIM_CCMR2_OC3M_Pos);  // force inactive
    TIM4->CCER |= TIM_CCER_CC3E;
    TIM4->EGR = TIM_EGR_UG;
    TIM4->CCER &= ~TIM_CCER_CC3E;
    // Restore toggle mode
    TIM4->CCMR2 = (TIM4->CCMR2 & ~TIM_CCMR2_OC3M_Msk) | (0x03 << TIM_CCMR2_OC3M_Pos);  // toggle mode



        /* ── 1. Reset ── */
        adc_done     = false;

        /* ── 2. Arm ADC + DMA ── */
        HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buf, ADC_BUF_SIZE);
        SMTC_HAL_TRACE_INFO("DMA Started\r\n");

        /* ── 3. Prepare TIM3 ── */
          __HAL_TIM_SET_AUTORELOAD(&htim2, TIM2_ARR_VAL);

          SMTC_HAL_TRACE_INFO("Set ARR\r\n");

	   /* ── Reset TIM4 state before starting ── */


        HAL_TIM_OC_Start_IT(&htim4, TIM_CHANNEL_3);
        SMTC_HAL_TRACE_INFO("TIM4 Started\r\n");




        /* ── 4. Start TIM2 → drives everything ── */
        HAL_TIM_Base_Start(&htim2);
        SMTC_HAL_TRACE_INFO("TIM2 Started\r\n");


        /* ── 5. Wait ── */
        while (!adc_done) {__WFI();}

        /* ── 6. Stop ── */
        HAL_TIM_Base_Stop(&htim2);
        HAL_TIM_OC_Stop_IT(&htim4, TIM_CHANNEL_3);
        HAL_ADC_Stop_DMA(&hadc1);
//        GPIOB->BSRR = (uint32_t)GPIO_PIN_8 << 16U;
//
//        for (int i = 0; i < ADC_BUF_SIZE; i++) {
//        	SMTC_HAL_TRACE_INFO("adc1,%lu\r\n", adc_buf[i]);
//        }
        /* ── 7. Goertzel ── */
        echo_result_t echo = Goertzel_Process(
            adc_buf, ADC_BUF_SIZE, DETECT_THRESHOLD
        );

        /* ── 8. Report ── */
        if (echo.detected)
        {
            SMTC_HAL_TRACE_INFO("ECHO: dist=%lu mm  tof=%lu us  mag=%lu  blk=%lu\r\n",
                   echo.distance_mm,
                   echo.tof_us,
                   echo.magnitude_sq,
                   echo.block_index);
        }
        else
        {
            SMTC_HAL_TRACE_INFO("NO ECHO\r\n");
        }

        /* ── 9. Wait ── */
//        HAL_Delay(5000000);

}
