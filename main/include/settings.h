#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdint.h>
#include "hal/ledc_types.h"
#include "portmacro.h"

/// Core Section
static constexpr uint32_t    core_task_0_size           = 8192U;
static constexpr uint32_t    core_task_1_size           = 8192U;
static constexpr char        core_task_0_name[]         = "Core 0 Task";
static constexpr char        core_task_1_name[]         = "Core 1 Task";
static constexpr UBaseType_t core_task_default_priority = 1U;

/// LCD Pinout Section (Based on ILI9488)
static constexpr int32_t lcd_pinout_led = 5;

/// LCD Backlight Section
static constexpr ledc_timer_t     lcd_backlight_timer             = LEDC_TIMER_0;
static constexpr ledc_mode_t      lcd_backlight_speed_mode        = LEDC_LOW_SPEED_MODE;
static constexpr ledc_channel_t   lcd_backlight_channel           = LEDC_CHANNEL_0;
static constexpr ledc_timer_bit_t lcd_backlight_duty_resolution   = LEDC_TIMER_12_BIT;
static constexpr uint32_t         lcd_backlight_frequency         = 10000;
static constexpr int32_t          lcd_backlight_default_fade_time = 1000;

#endif
