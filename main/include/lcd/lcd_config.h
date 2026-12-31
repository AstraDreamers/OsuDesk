/*

osu!desk - A simple standee that displays your current osu stats and rank.
Copyright (C) 2026  AstraDreamers

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.

*/

// Happy new year 2027!

#ifndef LCD_CONFIG_H
#define LCD_CONFIG_H

#include <stdint.h>

#include "hal/ledc_types.h"
#include "soc/gpio_num.h"

/// Pinout Section
static constexpr int32_t lcd_pinout_led = 5;

static constexpr int32_t    lcd_pinout_tclk = 15;
static constexpr int32_t    lcd_pinout_tcs  = 16;
static constexpr int32_t    lcd_pinout_tdin = 17;
static constexpr int32_t    lcd_pinout_tdo  = 18;
static constexpr gpio_num_t lcd_pinout_tirq = GPIO_NUM_8;

/// Touch Section
static constexpr int32_t lcd_touch_spi_speed           = 1000000;
static constexpr int32_t lcd_touch_spi_mode            = 0;
static constexpr int32_t lcd_touch_spi_max_transfer_sz = 4096;
static constexpr int32_t lcd_touch_spi_max_queue_sz    = 2;

/// Backlight Section
static constexpr ledc_timer_t     lcd_backlight_timer             = LEDC_TIMER_0;
static constexpr ledc_mode_t      lcd_backlight_speed_mode        = LEDC_LOW_SPEED_MODE;
static constexpr ledc_channel_t   lcd_backlight_channel           = LEDC_CHANNEL_0;
static constexpr ledc_timer_bit_t lcd_backlight_duty_resolution   = LEDC_TIMER_12_BIT;
static constexpr uint32_t         lcd_backlight_frequency         = 10000U;
static constexpr int32_t          lcd_backlight_default_fade_time = 100;

#endif
