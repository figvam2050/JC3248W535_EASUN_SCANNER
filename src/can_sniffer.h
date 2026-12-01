#ifndef CAN_SNIFFER_H
#define CAN_SNIFFER_H

#include <Arduino.h>
#include "driver/twai.h"

// Adjust these GPIO pins to match your CAN transceiver (e.g. TJA1050 / SN65HVD230)
#ifndef CAN_TX_PIN
#define CAN_TX_PIN 17
#endif
#ifndef CAN_RX_PIN
#define CAN_RX_PIN 18
#endif

class CanSniffer {
public:
    bool begin();
    void stop();
    void update();

    bool isRunning() const { return _running; }
    uint32_t getRxFrames() const { return _rxFrames; }

private:
    bool _running = false;
    uint32_t _rxFrames = 0;
};

extern CanSniffer CanBus;

#endif // CAN_SNIFFER_H

