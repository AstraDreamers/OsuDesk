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

#ifndef CORE_H
#define CORE_H

#include "freertos/idf_additions.h"
#include "lcd/lcd_touch.h"

/// @brief The handle for the core.
///
typedef struct {
    TaskHandle_t       task_handle_0;
    TaskHandle_t       task_handle_1;
    lcd_touch_handle_t lcd_touch_handle;
} core_handle_t;

/// @brief Initialize core.
///
/// @param handle The core handle.
void core_init(core_handle_t *handle);

/// @brief Run the core.
///
/// @param handle The core handle.
void core_run(core_handle_t *handle);

/// @brief The task that runs on Core 0.
///
/// @param pv_parameters Custom parameters.
void core_run_task_0(void *pv_parameters);

/// @brief The task that runs on core 1.
///
/// @param pv_parameters Custom parameters.
void core_run_task_1(void *pv_parameters);

#endif
