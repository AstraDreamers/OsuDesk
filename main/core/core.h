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

#ifndef CORE_H
#define CORE_H

#include <stdint.h>

#include "freertos/idf_additions.h"
#include "portmacro.h"

static constexpr uint32_t    core_task_0_size           = 8192U;
static constexpr uint32_t    core_task_1_size           = 8192U;
static constexpr char        core_task_0_name[]         = "Core 0 Task";
static constexpr char        core_task_1_name[]         = "Core 1 Task";
static constexpr UBaseType_t core_task_default_priority = 1U;

typedef struct {
    TaskHandle_t task_handle_0;
    TaskHandle_t task_handle_1;
} core_handle_t;

void core_init(core_handle_t *core_handle);
void core_run(core_handle_t *core_handle);
void core_run_task_0(void *pv_parameters);
void core_run_task_1(void *pv_parameters);

#endif
