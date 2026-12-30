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

#include <stdio.h>

#include "core.h"
#include "freertos/idf_additions.h"
#include "freertos/task.h"

void core_init(core_handle_t *core_handle) {
    core_handle->task_handle_0 = nullptr;
    core_handle->task_handle_1 = nullptr;
}

void core_run(core_handle_t *core_handle) {
    xTaskCreatePinnedToCore(core_run_task_0, core_task_0_name, core_task_0_size, core_handle,
                            core_task_default_priority, &core_handle->task_handle_0, 0U);
    xTaskCreatePinnedToCore(core_run_task_1, core_task_1_name, core_task_1_size, core_handle,
                            core_task_default_priority, &core_handle->task_handle_1, 1U);
}
