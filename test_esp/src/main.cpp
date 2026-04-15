#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_random.h"

#include "comms.h"

static const char* TAG = "packet_tx";

// Change these pins to match your wiring
static constexpr gpio_num_t PIN_NUM_MOSI = GPIO_NUM_23;
static constexpr gpio_num_t PIN_NUM_MISO = GPIO_NUM_19;
static constexpr gpio_num_t PIN_NUM_SCLK = GPIO_NUM_18;
static constexpr gpio_num_t PIN_NUM_CS   = GPIO_NUM_5;

// Simple placeholder CRC function.
// Replace this with your real CRC if needed.
static uint8_t compute_crc(const Packet& pkt) {
    uint8_t data_hi = static_cast<uint8_t>((pkt.data >> 8) & 0xFF);
    uint8_t data_lo = static_cast<uint8_t>(pkt.data & 0xFF);
    return static_cast<uint8_t>(pkt.setup ^ data_hi ^ data_lo);
}

static Packet make_random_packet() {
    uint8_t msg_type = esp_random() % 4;   // REQ, ERR, DATA, ACK
    uint8_t flag     = esp_random() % 4;   // 2-bit flag
    uint8_t cmd      = esp_random() % 16;  // 4-bit command
    uint16_t data    = static_cast<uint16_t>(esp_random() & 0xFFFF);

    Packet pkt;
    pkt.setup = make_setup(msg_type, flag, cmd);
    pkt.data  = data;
    pkt.crc   = compute_crc(pkt);

    return pkt;
}

static void log_packet(const Packet& pkt) {
    ESP_LOGI(TAG,
             "TX Packet: setup=0x%02X type=%u flag=%u cmd=%u data=0x%04X crc=0x%02X",
             pkt.setup,
             get_msg_type(pkt),
             get_message_flag(pkt),
             get_message_cmd(pkt),
             get_message_data(pkt),
             get_message_crc(pkt));
}

esp_err_t send_packet(spi_device_handle_t spi,
                      uint8_t msg_type,
                      uint8_t cmd,
                      uint16_t data)
{
    constexpr uint8_t flag = 0b01;

    uint8_t setup = make_setup(msg_type, flag, cmd);

    Packet pkt = build_packet(setup, data, 0);
    pkt.crc = compute_crc(pkt);

    // Send in explicit byte order:
    uint8_t tx_buf[4];
    tx_buf[0] = pkt.setup;
    tx_buf[1] = static_cast<uint8_t>((pkt.data >> 8) & 0xFF);
    tx_buf[2] = static_cast<uint8_t>(pkt.data & 0xFF);
    tx_buf[3] = pkt.crc;

    spi_transaction_t t = {};
    t.length = 8 * sizeof(tx_buf);
    t.tx_buffer = tx_buf;
    t.rx_buffer = nullptr;

    return spi_device_transmit(spi, &t);
}

extern "C" void app_main(void) {
    esp_err_t ret;

    spi_bus_config_t buscfg = {};
    buscfg.mosi_io_num = PIN_NUM_MOSI;
    buscfg.miso_io_num = PIN_NUM_MISO;
    buscfg.sclk_io_num = PIN_NUM_SCLK;
    buscfg.quadwp_io_num = -1;
    buscfg.quadhd_io_num = -1;
    buscfg.max_transfer_sz = sizeof(Packet);

    spi_device_interface_config_t devcfg = {};
    devcfg.clock_speed_hz = 1 * 1000 * 1000; // 1 MHz
    devcfg.mode = 0;
    devcfg.spics_io_num = PIN_NUM_CS;
    devcfg.queue_size = 1;

    spi_device_handle_t spi;
    ret = spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO);
    ESP_ERROR_CHECK(ret);

    ret = spi_bus_add_device(SPI2_HOST, &devcfg, &spi);
    ESP_ERROR_CHECK(ret);

    ESP_LOGI(TAG, "SPI initialized");

    while (true) {
        Packet pkt = make_random_packet();
        log_packet(pkt);

        // Send raw packet bytes exactly as laid out in memory.
        // On ESP32 this struct will normally be 4 bytes:
        // [setup][data low/high depending on endianness][crc]
        //
        // If you need a fixed byte order across systems, pack manually instead.
        spi_transaction_t t = {};
        t.length = sizeof(Packet) * 8;
        t.tx_buffer = &pkt;

        ret = spi_device_transmit(spi, &t);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "SPI transmit failed: %s", esp_err_to_name(ret));
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}


