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

#pragma once

#include <atomic>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace core {
    namespace core_cfg {
        inline constexpr auto core_0_stack_size{8192U};
        inline constexpr auto core_1_stack_size{8192U};
        inline constexpr auto task_0_name{"Core 0 Task"};
        inline constexpr auto task_1_name{"Core 1 Task"};
        inline constexpr auto task_priority_default{5U};
    } // namespace core_cfg

    class core {
    public:
        core();
        ~core();

        core(const core &)            = delete;
        core &operator=(const core &) = delete;
        core(core &&)                 = delete;
        core &operator=(core &&)      = delete;

        bool run();
        void stop();

    private:
        static void task_core_0(void *pv_parameters);
        static void task_core_1(void *pv_parameters);

        void run_core_0();
        void run_core_1();

        TaskHandle_t      task_handle_core_0{nullptr};
        TaskHandle_t      task_handle_core_1{nullptr};
        std::atomic<bool> running{false};
    };
};
