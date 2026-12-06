#include <Arduino.h>
#include <driver/twai.h>
#include "Config.h"
#include "CAN_Module.h"

static bool ready = false;

bool CAN_Init() {
    
    twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(
        (gpio_num_t)CAN_TX, (gpio_num_t)CAN_RX,
        CAN_BENCH_MODE ? TWAI_MODE_NORMAL : TWAI_MODE_LISTEN_ONLY);
    twai_timing_config_t t = TWAI_TIMING_CONFIG_500KBITS();
    twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    if (twai_driver_install(&g, &t, &f) != ESP_OK) return false;
    ready = (twai_start() == ESP_OK);
    return ready;
}

void CAN_Read(int &soc, float &speed) {
    
    if (!ready) return;
    twai_message_t msg;
    
    for (int i = 0; i < 20 && twai_receive(&msg, 0) == ESP_OK; i++) {
        if (msg.extd || msg.rtr) continue;
        // DEMO IDs and byte positions, not an actual vehicle specification.
        if (msg.identifier == 0x101 && msg.data_length_code >= 1)
            soc = msg.data[0] <= 100 ? msg.data[0] : -1;
        if (msg.identifier == 0x102 && msg.data_length_code >= 2) {
            uint16_t raw = ((uint16_t)msg.data[0] << 8) | msg.data[1];
            speed = raw * 0.1f;
        }
    }
}
