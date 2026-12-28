/* Copyright 2023 Cipulot
 * Copyright 2026 ramonimbao
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#define MATRIX_ROWS 6
#define MATRIX_COLS 15

#define UNUSED_POSITIONS_LIST { {3,12}, {4,1}, {5,3}, {5,4}, {5,5}, {5,7}, {5,8}, {5,9} }

#define MATRIX_ROW_PINS \
    { A10, A3, A4, A8, A9, B6 }

#define AMUX_COUNT 2
#define AMUX_MAX_COLS_COUNT 8

#define AMUX_EN_PINS \
    { B0, B7 }

#define AMUX_SEL_PINS \
    { A5, A6, A7 }

#define AMUX_COL_CHANNELS_SIZES \
    { 8, 8 }

#define AMUX_0_COL_CHANNELS { 6, 4, 7, 5, 3, 0, 1, 2 }
#define AMUX_1_COL_CHANNELS { 3, 0, 1, 2, 4, 6, 7, 5 }

#define AMUX_COL_CHANNELS AMUX_0_COL_CHANNELS, AMUX_1_COL_CHANNELS

#define DISCHARGE_PIN A0
#define ANALOG_PORT A1

#define DEFAULT_ACTUATION_MODE 0
#define DEFAULT_MODE_0_ACTUATION_LEVEL 550
#define DEFAULT_MODE_0_RELEASE_LEVEL 500
#define DEFAULT_MODE_1_INITIAL_DEADZONE_OFFSET DEFAULT_MODE_0_ACTUATION_LEVEL
#define DEFAULT_MODE_1_ACTUATION_OFFSET 70
#define DEFAULT_MODE_1_RELEASE_OFFSET 70
#define DEFAULT_EXTREMUM 1023
#define EXPECTED_NOISE_FLOOR 0
#define NOISE_FLOOR_THRESHOLD 200
#define BOTTOMING_CALIBRATION_THRESHOLD 100
#define DEFAULT_NOISE_FLOOR_SAMPLING_COUNT 30
#define DEFAULT_BOTTOMING_READING 1023
#define DEFAULT_CALIBRATION_STARTER true

#define DISCHARGE_TIME 10

#define EECONFIG_KB_DATA_SIZE ((MATRIX_ROWS * MATRIX_COLS + 2) * 2 + 5)

/* RGB */
// #define WS2812_PWM_COMPLEMENTARY_OUTPUT
// #define WS2812_PWM_DRIVER PWMD8
// #define WS2812_PWM_CHANNEL 1
// #define WS2812_PWM_PAL_MODE 2
// // #define WS2812_PWM_DMA_STREAM STM32_DMA1_STREAM5
// #define WS2812_PWM_DMAMUX_ID STM32_DMAMUX1_TIM8_UP
// #define WS2812_PWM_DMA_CHANNEL 1
// #define WS2812_EXTERNAL_PULLUP
