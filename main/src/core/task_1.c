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

#include <stdio.h>

#include "core/core.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "lcd/lcd_backlight.h"
#include "lcd/lcd_touch.h"

void core_run_task_1(void *pv_parameters) {
    [[maybe_unused]] core_handle_t *core_handle = (core_handle_t *) pv_parameters;

    bool last_report = false;

    while (true) {
        auto report = lcd_touch_get(&core_handle->lcd_touch_handle);

        if (report.touched == true) {
            printf("x: %d\ty: %d\tz1: %d\tz2: %d\n", report.x, report.y, report.z1, report.z2);
        }

        if (report.touched != last_report && report.touched == true) {
            lcd_backlight_set(4095U);
        }

        if (report.touched != last_report && report.touched == false) {
            lcd_backlight_set(0U);
        }

        last_report = report.touched;

        vTaskDelay(pdMS_TO_TICKS(10U));
    }

    vTaskDelete(nullptr);
}
