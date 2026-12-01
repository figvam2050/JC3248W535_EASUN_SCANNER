#include "can_sniffer.h"
#include "sd_logger.h"

CanSniffer CanBus;

bool CanSniffer::begin() {
    if (_running) return true;

    twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT((gpio_num_t)CAN_TX_PIN, (gpio_num_t)CAN_RX_PIN, TWAI_MODE_LISTEN_ONLY);
    g_config.rx_queue_len = 64;
    twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();
    twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

    if (twai_driver_install(&g_config, &t_config, &f_config) != ESP_OK) {
        Serial.println("[CAN] Failed to install TWAI driver");
        return false;
    }
    if (twai_start() != ESP_OK) {
        Serial.println("[CAN] Failed to start TWAI");
        twai_driver_uninstall();
        return false;
    }

    _rxFrames = 0;
    _running = true;
    Serial.printf("[CAN] TWAI started in LISTEN_ONLY 500kbps (TX=%d, RX=%d)\n", CAN_TX_PIN, CAN_RX_PIN);
    return true;
}

void CanSniffer::stop() {
    if (!_running) return;
    twai_stop();
    twai_driver_uninstall();
    _running = false;
    Serial.println("[CAN] TWAI stopped");
}

void CanSniffer::update() {
    if (!_running) return;

    twai_message_t msg;
    while (twai_receive(&msg, 0) == ESP_OK) {
        _rxFrames++;
        Logger.logCanFrame(msg.identifier, msg.data_length_code, msg.data, msg.extd);
    }
}

