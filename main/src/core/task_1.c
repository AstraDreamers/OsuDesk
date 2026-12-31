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

#include "core/core.h"
#include "freertos/idf_additions.h"
#include "lcd/lcd_backlight.h"
#include "portmacro.h"

void core_run_task_1(void *pv_parameters) {
    [[maybe_unused]] core_handle_t *core_handle = (core_handle_t *) pv_parameters;

    lcd_backlight_init();
    lcd_backlight_set(4095);

    while (true) {
        vTaskDelay(portMAX_DELAY);
    }

    vTaskDelete(nullptr);
}
