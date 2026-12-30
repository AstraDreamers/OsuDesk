#ifndef PINOUT_H
#define PINOUT_H

/// ILI9488 3.5" LCD Display Pin Mapping

#include <stdint.h>

static constexpr uint32_t lcd_pin_cs   = 10U;
static constexpr uint32_t lcd_pin_rst  = 6U;
static constexpr uint32_t lcd_pin_dc   = 7U;
static constexpr uint32_t lcd_pin_mosi = 11U;
static constexpr uint32_t lcd_pin_sck  = 12U;
static constexpr uint32_t lcd_pin_led  = 5U;
static constexpr uint32_t lcd_pin_miso = 13U;
static constexpr uint32_t lcd_pin_tclk = 15U;
static constexpr uint32_t lcd_pin_tcs  = 16U;
static constexpr uint32_t lcd_pin_tdin = 17U;
static constexpr uint32_t lcd_pin_tdo  = 18U;
static constexpr uint32_t lcd_pin_tirq = 8U;

#endif
