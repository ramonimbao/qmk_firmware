/* Copyright 2023 weimao (@luantty2)
   Copyright 2023 RephlexZero (@RephlexZero)
   SPDX-License-Identifier: GPL-2.0-or-later */

#pragma once

/* USB HS */
#define USB_DRIVER USBD2
#define USB_MUX_SEL_PIN B14

/* MATRIX */
#define ACTUATION_OFFSET 600
#define RELEASE_OFFSET 680
#define DEFAULT_IDLE 2048      // default value before tuning is completed
#define MATRIX_ROWS 6
#define MATRIX_COLS 20
#define HE_MATRIX_ROWS 6
#define HE_MATRIX_COLS 20

#define MUXES 8
#define MUX_PINS { A4, A2, A1, A0, A6, A7, C4, C5 }
// ADC12_IN4, ADC123_IN2, ADC123_IN1, ADC123_IN0, ADC12_IN6, ADC12_IN7, ADC12_IN14, ADC12_IN15
#define MUX_SELECTOR_PINS { D2, B3, B6, B4 }

// MUX_INDEX[MUX][ROW][COL]
// Repeating [row][col]s most likely mean an overlaying switch in the matrix
#define XXXXXX {255,255}
#define MUX_INDEX { \
    { {3, 1}, {2, 1}, {1, 1}, {0, 1}, {0, 0}, {1, 0}, {2, 0}, {2, 0}, {3, 0}, {4, 0}, {4, 0}, {5, 0}, {5, 0}, XXXXXX, {5, 1}, {4, 1} }, \
    { {2, 3}, {2, 3}, {1, 3}, {0, 3}, {0, 2}, {1, 2}, {2, 2}, {3, 2}, XXXXXX, {4, 2}, {5, 2}, {5, 2}, {5, 3}, {4, 3}, {4, 3}, {3, 3} }, \
    { {2, 5}, {1, 5}, {3, 5}, {0, 5}, {0, 4}, {1, 4}, {2, 4}, {3, 4}, {4, 4}, {4, 4}, {4, 5}, {5, 4}, {5, 4}, {5, 5}, {5, 5}, {4, 6} }, \
    { {1, 8}, {0, 8}, {0, 7}, {2, 7}, {0, 6}, {1, 7}, {1, 6}, {2, 6}, {3, 6}, {3, 7}, {5, 6}, {5, 6}, {4, 7}, {4, 8}, {4, 9}, {3, 8} }, \
    { {2,10}, {1,11}, {0,10}, {0, 9}, {1,10}, {2, 9}, {1, 9}, {2, 8}, {3, 9}, {4,10}, {5,10}, {5,10}, {4,11}, {4,12}, {3,10}, {3,11} }, \
    { {2,13}, {1,14}, {0,12}, {1,13}, {2,12}, {0,11}, {1,12}, {2,11}, {3,12}, {4,13}, {5,14}, {4,14}, {3,13}, XXXXXX, XXXXXX, XXXXXX }, \
    { {3,16}, {1,16}, {0,16}, {0,15}, {2,15}, {1,15}, {0,14}, {2,14}, {3,14}, {3,15}, {4,15}, {5,15}, {5,15}, {5,17}, {4,17}, {3,16} }, \
    { {2,19}, {1,19}, {0,19}, {0,17}, {1,18}, {1,17}, {1,17}, {2,17}, {3,17}, {4,18}, {5,18}, {5,19}, {4,19}, XXXXXX, {3,19}, {3,17} }  \
}

/* RGB */
#define WS2812_SPI_DRIVER SPID3
#define WS2812_SPI_MOSI_PAL_MODE 0
#define WS2812_SPI_SCK_PIN C12
#define WS2812_SPI_SCK_PAL_MODE 0
#define WS2812_EXTERNAL_PULLUP
#define RGB_MATRIX_LED_COUNT 3

/* VIA */
#define EECONFIG_KB_DATA_SIZE ((MATRIX_ROWS * MATRIX_COLS + 2) * 2 + 1)

/* ADC */
#define ADC_CIRCULAR_BUFFER TRUE
#define ADC_SAMPLING_RATE ADC_SAMPLE_3
#define ADC_RESOLUTION ADC_CFGR1_RES_12BIT

/* DEBUG */
#define DEBUG_MATRIX_SCAN_RATE
#define HESM_DEBUG

/* EEPROM related */
#define DYNAMIC_KEYMAP_LAYER_COUNT 2
