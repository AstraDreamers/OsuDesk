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

#include "core.hpp"

#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"

core::core::core() = default;

core::core::~core() { stop(); }

bool core::core::run() {
    if (running.exchange(true)) {
        return false;
    }

    const auto is_ok_0{xTaskCreatePinnedToCore(task_core_0, core_cfg::task_0_name, core_cfg::core_0_stack_size, this,
                                               core_cfg::task_priority_default, &task_handle_core_0, 0)};
    const auto is_ok_1{xTaskCreatePinnedToCore(task_core_1, core_cfg::task_1_name, core_cfg::core_1_stack_size, this,
                                               core_cfg::task_priority_default, &task_handle_core_1, 1)};

    if (is_ok_0 != pdPASS || is_ok_1 != pdPASS) {
        stop();
        return false;
    }

    return true;
}

void core::core::stop() {
    running.store(false);

    while (task_handle_core_0 != nullptr || task_handle_core_1 != nullptr) {
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void core::core::task_core_0(void *pv_parameters) {
    auto *self{static_cast<core *>(pv_parameters)};
    self->run_core_0();
    self->task_handle_core_1 = nullptr;
    vTaskDelete(nullptr);
}

void core::core::task_core_1(void *pv_parameters) {
    auto *self{static_cast<core *>(pv_parameters)};
    self->run_core_1();
    self->task_handle_core_1 = nullptr;
    vTaskDelete(nullptr);
}