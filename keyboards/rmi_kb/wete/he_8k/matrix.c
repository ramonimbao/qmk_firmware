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

#include "he_switch_matrix.h"
#include "matrix.h"
#include "print.h"

// const uint32_t extra_switch_pins[] =  EXTRA_SWITCH_PINS;

// void extra_switch_init(void) {
//     for (int i = 0; i < EXTRA_SWITCHES; i++) {
//         setPinInputHigh(extra_switch_pins[i]);
//     }
// }

void matrix_init_custom(void) {
    hesm_init();
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    bool updated = hesm_matrix_scan(current_matrix);

#ifdef CONSOLE_ENABLE
    #ifdef HESM_DEBUG
    static int cnt = 0;

    if (cnt++ == 500) {
        cnt = 0;
        hesm_print_debug();
        hesm_print_matrix(current_matrix);
        matrix_print();
    }
    #endif
#endif

    return updated;
}
