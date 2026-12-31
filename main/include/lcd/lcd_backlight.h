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

#ifndef LCD_BACKLIGHT_H
#define LCD_BACKLIGHT_H

#include <stdint.h>

/// @brief Initialize LCD Backlight.
///
void lcd_backlight_init();

/// @brief Set target brightness, and then the backlight will fade to that value.
///
/// @param target_brightness The target brightness that you want to set.
void lcd_backlight_set(uint32_t target_brightness);

#endif
