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

#ifndef LCD_TOUCH_H
#define LCD_TOUCH_H

#include <stdint.h>

#include "driver/spi_master.h"

/// @brief The handle for LCD Touch.
///
typedef struct {
    spi_device_handle_t spi_handle;
} lcd_touch_handle_t;

/// @brief The report that contains read value from XPT2046.
///
typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t z1;
    uint16_t z2;
    bool     touched;
} lcd_touch_report_t;

/// @brief Initialize LCD's XPT2046 Touch.
///
/// @param handle The touch handle.
void lcd_touch_init(lcd_touch_handle_t *handle);

/// @brief Get the touch report from XPT2046.
///
/// @param handle The touch handle.
/// @return lcd_touch_report_t The touch report that contains reading results.
lcd_touch_report_t lcd_touch_get(lcd_touch_handle_t *handle);

#endif
