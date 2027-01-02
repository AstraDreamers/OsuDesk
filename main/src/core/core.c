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
#include "core/core_config.h"
#include "freertos/idf_additions.h"
#include "freertos/task.h"
#include "lcd/lcd_backlight.h"
#include "lcd/lcd_touch.h"

void core_init(core_handle_t *handle) {
    handle->task_handle_0 = nullptr;
    handle->task_handle_1 = nullptr;

    lcd_backlight_init();
    lcd_touch_init(&handle->lcd_touch_handle);
}

void core_run(core_handle_t *handle) {
    xTaskCreatePinnedToCore(core_run_task_0, core_task_0_name, core_task_0_size, handle, core_task_default_priority,
                            &handle->task_handle_0, 0U);
    xTaskCreatePinnedToCore(core_run_task_1, core_task_1_name, core_task_1_size, handle, core_task_default_priority,
                            &handle->task_handle_1, 1U);
}
