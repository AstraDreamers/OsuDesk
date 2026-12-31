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

#include <stdint.h>

#include "driver/ledc.h"
#include "esp_err.h"
#include "hal/ledc_types.h"
#include "lcd/lcd_backlight.h"
#include "lcd/lcd_config.h"
#include "soc/clk_tree_defs.h"

void lcd_backlight_init() {
    const ledc_timer_config_t timer_cfg = {
            .speed_mode      = lcd_backlight_speed_mode,
            .duty_resolution = lcd_backlight_duty_resolution,
            .timer_num       = lcd_backlight_timer,
            .freq_hz         = lcd_backlight_frequency,
            .clk_cfg         = LEDC_AUTO_CLK,
    };

    const ledc_channel_config_t channel_cfg = {
            .speed_mode = lcd_backlight_speed_mode,
            .channel    = lcd_backlight_channel,
            .timer_sel  = lcd_backlight_timer,
            .gpio_num   = lcd_pinout_led,
            .duty       = 0U,
            .hpoint     = 0,
    };

    ESP_ERROR_CHECK(ledc_timer_config(&timer_cfg));
    ESP_ERROR_CHECK(ledc_channel_config(&channel_cfg));
    ESP_ERROR_CHECK(ledc_fade_func_install(0));
}

void lcd_backlight_set(uint32_t target_brightness) {
    ESP_ERROR_CHECK(ledc_set_fade_with_time(lcd_backlight_speed_mode, lcd_backlight_channel, target_brightness,
                                            lcd_backlight_default_fade_time));
    ESP_ERROR_CHECK(ledc_fade_start(lcd_backlight_speed_mode, lcd_backlight_channel, LEDC_FADE_NO_WAIT));
}
