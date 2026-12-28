// Copyright 2023 weimao (@luantty2)
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include_next <mcuconf.h>

#undef STM32_USB_USE_OTG1
#define STM32_USB_USE_OTG1                  FALSE
#undef STM32_USB_USE_OTG2
#define STM32_USB_USE_OTG2                  TRUE

#undef STM32_ADC_USE_ADC1
#define STM32_ADC_USE_ADC1                  TRUE
// #undef STM32_ADC_ADC1_DMA_STREAM
// #define STM32_ADC_ADC1_DMA_STREAM STM32_DMA_STREAM_ID(1, 1)

#undef STM32_SPI_USE_SPI3
#define STM32_SPI_USE_SPI3                  TRUE
