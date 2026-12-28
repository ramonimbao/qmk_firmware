/* Copyright 2025 ramonimbao
 * Copyright 2023 sporkus
 * Copyright 2023 Cipulot
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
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

#include <math.h>
#include "he_switch_matrix.h"
#include "analog.h"
#include "atomic_util.h"
#include "print.h"

/* Pin and port array */
const uint32_t mux_selector_pins[] = MUX_SELECTOR_PINS;

static pin_t mux_pins[] = MUX_PINS;
static adc_mux adcMuxes[MUXES] = {0};
static uint16_t hesm_sw_value[HE_MATRIX_ROWS][HE_MATRIX_COLS] = {0};
static uint8_t mux_index[MUXES][16][2] = MUX_INDEX;

static hesm_threshold_t hesm_thresholds[HE_MATRIX_ROWS][HE_MATRIX_COLS];
static int16_t hesm_tuning_data[HE_MATRIX_ROWS][HE_MATRIX_COLS];
static uint32_t hesm_is_tuning = 1e5; // Tunes HE config until this counter reaches 0

/* fancy printing */
const char* red = "\x1b[31m";
const char* reset = "\x1b[0m";

// We select the channel of each mux. For example, selecting channel 0 would let us read
// all the channel 0 of all the muxes since each mux is connected to a separate analog pin.
static inline void select_ch(uint8_t ch) {
    uint8_t active_ch = (ch & 16) ? 1 : 0;

    writePin(mux_selector_pins[0], active_ch & 1);
    writePin(mux_selector_pins[1], active_ch & 2);
    writePin(mux_selector_pins[2], active_ch & 4);
    writePin(mux_selector_pins[3], active_ch & 8);
}

/// @brief hardware initialization for mux
static inline void init_mux(void) {
    for (uint8_t i = 0; i < 4; i++) {
        setPinOutput(mux_selector_pins[i]);
    }
}

void hesm_config_init(void) {
    eeconfig_read_kb_datablock(&hesm_config, 0, sizeof(hesm_config));
    for (uint8_t i = 0; i < HE_MATRIX_ROWS; i++) {
        for (uint8_t j = 0; j < HE_MATRIX_COLS; j++) {
            if (! hesm_config.configured) {
                // fallback to default values
                hesm_config.actuation_offset = ACTUATION_OFFSET;
                hesm_config.release_offset = RELEASE_OFFSET;
                hesm_config.idle[i][j] = DEFAULT_IDLE;
            }
            hesm_tuning_data[i][j] = hesm_config.idle[i][j];
        }
    }
    hesm_update_thresholds();
}

void hesm_config_update(void) {
    for (uint8_t i = 0; i < HE_MATRIX_ROWS; i++) {
        for (uint8_t j = 0; j < HE_MATRIX_COLS; j++) {
            hesm_config.idle[i][j] = hesm_tuning_data[i][j];
        }
    }

    uprintf("Writing current actuation points to presistent storage\n");
    eeconfig_update_kb_datablock(&hesm_config, 0, sizeof(hesm_config));
    hesm_print_debug();
}

void hesm_eeprom_clear(void) {
    uprintln("\nClearing HE config");
    hesm_config.configured = 0;
    hesm_config.actuation_offset = ACTUATION_OFFSET;
    hesm_config.release_offset = RELEASE_OFFSET;
    for (uint8_t i = 0; i < HE_MATRIX_ROWS; i++) {
        for (uint8_t j = 0; j < HE_MATRIX_COLS; j++) {
            hesm_config.idle[i][j] = 0;
        }
    }
    eeconfig_update_kb_datablock(&hesm_config, 0, sizeof(hesm_config));
    hesm_is_tuning = 1e5;
}

void hesm_ap_inc(void) {
    int16_t max_offset = 400;
    uprintf("\nIncreasing actuation point (less sensitive)\n");
    int16_t offset_diff = ACTUATION_OFFSET - RELEASE_OFFSET;
    hesm_config.actuation_offset += 15;
    hesm_config.release_offset += 15;

    if (hesm_config.actuation_offset > max_offset || hesm_config.release_offset > max_offset) {
        uprintf("\nActuation point at maximum\n");
        hesm_config.actuation_offset = max_offset;
        hesm_config.release_offset = max_offset;

        if (offset_diff > 0) {
            hesm_config.release_offset = hesm_config.actuation_offset - offset_diff;
        } else {
            hesm_config.actuation_offset = hesm_config.release_offset - offset_diff;
        }
    }

    hesm_update_thresholds();
    hesm_config_update();
}

void hesm_ap_dec(void) {
    int16_t min_offset = 50;
    uprintf("\nDecreasing actuation point (more sensitive)\n");
    int16_t offset_diff = ACTUATION_OFFSET - RELEASE_OFFSET;
    hesm_config.actuation_offset -= 15;
    hesm_config.release_offset -= 15;

    if (hesm_config.actuation_offset < min_offset || hesm_config.release_offset < min_offset) {
        uprintf("\nActuation point at minimum\n");
        hesm_config.actuation_offset = min_offset;
        hesm_config.release_offset = min_offset;

        if (offset_diff > 0) {
            hesm_config.actuation_offset = hesm_config.release_offset + offset_diff;
        } else {
            hesm_config.release_offset = hesm_config.actuation_offset + offset_diff;
        }
    }

    hesm_update_thresholds();
    hesm_config_update();
}


void hesm_init(void) {
    for (uint8_t i=0; i<MUXES; i++) {
        palSetLineMode(mux_pins[i], PAL_MODE_INPUT_ANALOG);
        adcMuxes[i] = pinToMux(mux_pins[i]);
        //Dummy call to make sure that adcStart() has been called in the appropriate state
        adc_read(adcMuxes[i]);
    }
    init_mux();
    hesm_config_init();
}

void hesm_update_tuning_data(int16_t new_value, uint8_t row, uint8_t col) {
    if (new_value < DEFAULT_IDLE + ACTUATION_OFFSET) {
        float curr = hesm_tuning_data[row][col];
        float adjusted = curr + ((float)new_value - curr) * 0.02;
        hesm_tuning_data[row][col] = round(adjusted);
    }
}

void hesm_update_thresholds(void) {
    for (uint8_t i = 0; i < HE_MATRIX_ROWS; i++) {
        for (uint8_t j = 0; j < HE_MATRIX_COLS; j++) {
            int16_t idle = hesm_tuning_data[i][j];
            hesm_thresholds[i][j].actuation =  idle + hesm_config.actuation_offset;
            hesm_thresholds[i][j].release = idle + hesm_config.release_offset;
        }
    }
}

void hesm_readkeys_raw(uint8_t ch, uint16_t output[MUXES]) {
    // for (uint8_t i=0; i<MUXES; i++) {
    //     sw_raw_value[i] = 0;
    // }

    select_ch(ch);

    ATOMIC_BLOCK_FORCEON {
        __asm__ __volatile__("nop;nop;nop;\n\t");
        for (uint8_t i=0; i<MUXES; i++) {
            // sw_raw_value[i] = adc_read(adcMuxes[i]);
            output[i] = adc_read(adcMuxes[i]);
        }
    }
    // return sw_raw_value;
}

/// Comparing ADC reading to threshold to update press/release state of key
bool hesm_update_key(matrix_row_t* current_row, uint8_t row, uint8_t col, uint16_t sw_value) {
    bool current_state = (*current_row >> col) & 1;

    // Press to release
    if (current_state && sw_value < hesm_thresholds[row][col].release) {
        *current_row &= ~(1 << col);
        return true;
    }

    // Release to press
    if (!current_state && sw_value > hesm_thresholds[row][col].actuation) {
        *current_row |= (1 << col);
        return true;
    }

    return false;
}

void hesm_print_matrix(matrix_row_t current_matrix[]) {
    uprintln();
    for (uint8_t i = 0; i < HE_MATRIX_ROWS; i++) {
        uprintf("[ADC readings]: ");
        for (uint8_t j = 0; j < HE_MATRIX_COLS; j++) {
            bool key_pressed = (current_matrix[i] >> j) & 1;

            if (key_pressed) {
                uprintf("%s%4u%s," , red, hesm_sw_value[i][j], reset);
            } else {
                uprintf("%4u," , hesm_sw_value[i][j]);
            }
        }
        uprintln();
    }
    uprintln();
}

void hesm_print_debug(void) {
    uprintln();
    bool tuned = hesm_config.configured;

    uprintf("Actuation/release offset: %u, %u\n", hesm_config.actuation_offset, hesm_config.release_offset);

    if (!tuned) {
        uprintln("HE config tuning....");
    }

    uprintf("Current idle readings:\n");
    for (uint8_t i = 0; i < HE_MATRIX_ROWS; i++) {
        for (uint8_t j = 0; j < HE_MATRIX_COLS; j++) {
            if (!tuned) {
                uprintf("%4u  ", hesm_tuning_data[i][j]);
            } else {
                uprintf("%4u  ", hesm_config.idle[i][j]);
            }

        }
        uprintln();
    }


    uprintf("\nActuation points:\n");

    for (uint8_t i = 0; i < HE_MATRIX_ROWS; i++) {
        for (uint8_t j = 0; j < HE_MATRIX_COLS; j++) {
            uprintf("%4u  ", hesm_thresholds[i][j].actuation);
        }
        uprintln();
    }
    uprintln();
}

// Scan key values and update matrix state
bool hesm_matrix_scan(matrix_row_t current_matrix[]) {
    bool updated = false;

    for (uint8_t ch = 0; ch < 16; ch++) {
        // uint16_t adc = hesm_readkeys_raw(row, col);
        // Read the values
        uint16_t values[8];
        hesm_readkeys_raw(ch, values);

        // Assign the values read to the appropriate matrix
        for (uint8_t mux=0; mux<MUXES; mux++) {
            uint8_t row = mux_index[mux][ch][0];
            uint8_t col = mux_index[mux][ch][1];

            hesm_sw_value[row][col] = values[mux];
            updated |= hesm_update_key(&current_matrix[row], row, col, values[mux]);

            if (! hesm_config.configured) {
                if (hesm_is_tuning > 0) {
                    hesm_is_tuning--;
                }
                hesm_update_tuning_data(values[mux], row, col);

                if (hesm_is_tuning == 0) {
                    uprintln("HE config tuning completed");
                    hesm_update_thresholds();
                    hesm_config.configured = true;
                    hesm_config_update();
                }
            }
        }
    }

    return updated;
}
