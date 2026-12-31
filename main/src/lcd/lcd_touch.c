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

#include "driver/gpio.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "esp_err.h"
#include "hal/gpio_types.h"
#include "hal/spi_types.h"
#include "lcd/lcd_config.h"
#include "lcd/lcd_touch.h"

static constexpr uint8_t xpt2046_cmd_x  = 0xD0;
static constexpr uint8_t xpt2046_cmd_y  = 0x90;
static constexpr uint8_t xpt2046_cmd_z1 = 0xB0;
static constexpr uint8_t xpt2046_cmd_z2 = 0xC0;

/// @brief Pack 2 bytes sent form XPT2046 into a readable `uint16_t`.
///
/// @param high The high byte.
/// @param low The low byte.
/// @return uint16_t Returned value.
static uint16_t xpt2046_pack_value(uint8_t high, uint8_t low) { return (((uint16_t) high << 8U) | low) >> 3U; }

/// @brief Read XPT2046's one single channel in one SPI transaction.
///
/// @param handle The touch handle.
/// @param command The command to send.
/// @return uint16_t The returned value.
static uint16_t xpt2046_read_channel(lcd_touch_handle_t *handle, uint8_t command) {
    uint8_t byte_tx[3U] = {0};
    uint8_t byte_rx[3U] = {0};

    byte_tx[0U] = command;

    spi_transaction_t transaction = {
            .length    = 3U * 8U,
            .tx_buffer = byte_tx,
            .rx_buffer = byte_rx,
    };

    ESP_ERROR_CHECK(spi_device_transmit(handle->spi_handle, &transaction));

    return xpt2046_pack_value(byte_rx[1U], byte_rx[2U]);
}

/// @brief Read all of the channels from XPT2046 in one SPI transaction.
///
/// @param handle The touch handle.
/// @param report The touch report.
static void xpt2046_read_full(lcd_touch_handle_t *handle, lcd_touch_report_t *report) {
    uint8_t byte_tx[12U] = {0};
    uint8_t byte_rx[12U] = {0};

    byte_tx[0U] = xpt2046_cmd_x;
    byte_tx[3U] = xpt2046_cmd_y;
    byte_tx[6U] = xpt2046_cmd_z1;
    byte_tx[9U] = xpt2046_cmd_z2;

    spi_transaction_t transaction = {
            .length    = 12U * 8U,
            .tx_buffer = byte_tx,
            .rx_buffer = byte_rx,
    };

    ESP_ERROR_CHECK(spi_device_transmit(handle->spi_handle, &transaction));

    report->x  = xpt2046_pack_value(byte_rx[1U], byte_rx[2U]);
    report->y  = xpt2046_pack_value(byte_rx[4U], byte_rx[5U]);
    report->z1 = xpt2046_pack_value(byte_rx[7U], byte_rx[8U]);
    report->z2 = xpt2046_pack_value(byte_rx[10U], byte_rx[11U]);
}

void lcd_touch_init(lcd_touch_handle_t *handle) {
    const spi_bus_config_t bus_cfg = {
            .mosi_io_num     = lcd_pinout_tdin,
            .miso_io_num     = lcd_pinout_tdo,
            .sclk_io_num     = lcd_pinout_tclk,
            .quadwp_io_num   = -1,
            .quadhd_io_num   = -1,
            .max_transfer_sz = lcd_touch_spi_max_transfer_sz,
    };

    const spi_device_interface_config_t interface_cfg = {
            .clock_speed_hz = lcd_touch_spi_speed,
            .mode           = lcd_touch_spi_mode,
            .spics_io_num   = lcd_pinout_tcs,
            .queue_size     = lcd_touch_spi_max_queue_sz,
    };

    ESP_ERROR_CHECK(spi_bus_initialize(SPI3_HOST, &bus_cfg, SPI_DMA_CH_AUTO));
    ESP_ERROR_CHECK(spi_bus_add_device(SPI3_HOST, &interface_cfg, &handle->spi_handle));

    // Initialize T_IRQ pin.
    ESP_ERROR_CHECK(gpio_reset_pin(lcd_pinout_tirq));
    ESP_ERROR_CHECK(gpio_set_direction(lcd_pinout_tirq, GPIO_MODE_INPUT));

    // Discard first read to let panel voltage settle.
    xpt2046_read_channel(handle, xpt2046_cmd_x);
}

lcd_touch_report_t lcd_touch_get(lcd_touch_handle_t *handle) {
    lcd_touch_report_t report = {
            .x       = 0U,
            .y       = 0U,
            .z1      = 0U,
            .z2      = 0U,
            .touched = (bool) gpio_get_level(lcd_pinout_tirq) == false,
    };

    if (report.touched == true) {
        xpt2046_read_full(handle, &report);
    }

    return report;
}
