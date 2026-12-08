#ifndef RS485_SNIFFER_H
#define RS485_SNIFFER_H

#include "bms_data.h"

// JST 1.25 Power/UART connector (P1)
#define RS485_RX_PIN 44
#define RS485_TX_PIN 43 // Enabled for battery response emulation

class RS485Sniffer {
public:
    void begin(HardwareSerial* serialPort = &Serial2);
    void update(BatteryPack* packs, SemaphoreHandle_t mutex);
    
    bool demoMode = false; // Disabled by default: real passive RS485 listening
    void updateDemo(BatteryPack* packs, SemaphoreHandle_t mutex);

    InverterQuery inverterInfo;
    bool enableEmulation = false;    // Passive listen by default
    uint8_t emulationProtocol = 0;   // 0 = Generic Modbus (0..25), 1 = Growatt ESS (1..40)

    // Scanner / Diagnostic Info
    uint32_t getCurrentBaud() const { return _baudRates[_baudIdx]; }
    uint32_t getRxPackets() const { return _rxPackets; }
    uint32_t getCrcErrors() const { return _crcErrors; }
    uint32_t getRawBytes() const { return _rawBytesCount; }
    bool isAutoScanEnabled() const { return _autoScan; }
    void setAutoScan(bool enable) { _autoScan = enable; }
    void setBaudRate(uint32_t baud);
    void sendBatteryResponse(uint8_t slaveAddr, uint8_t fc, uint16_t startReg, uint16_t regCount);

    // Active Master Polling Mode (for Datouboss RS485 scan)
    void startActiveMaster();
    void stopActiveMaster();
    void updateActiveMaster();
    bool isActiveMaster() const { return _activeMaster; }
    uint8_t getFoundSlaveCount() const { return _foundSlaveCount; }

private:
    HardwareSerial* _port = nullptr;
    uint8_t _rxBuf[512];
    size_t _rxLen = 0;
    uint32_t _lastByteTimeMs = 0;

    // Auto-scan baud configuration
    static const uint32_t _baudRates[];
    static const size_t _baudRatesCount;
    size_t _baudIdx = 0;
    uint32_t _lastBaudSwitchMs = 0;
    bool _autoScan = true;

    // Traffic statistics
    uint32_t _rxPackets = 0;
    uint32_t _crcErrors = 0;
    uint32_t _rawBytesCount = 0;

    // Active Master state
    bool _activeMaster = false;
    uint8_t _scanAddr = 1;
    uint8_t _foundSlaves[16] = {0};
    uint8_t _foundSlaveCount = 0;
    bool _discoveryDone = false;
    bool _extendedDone = false;
    uint8_t _pollSlaveIdx = 0;
    uint8_t _pollStep = 0;
    uint32_t _lastTxMs = 0;
    void sendModbusQuery(uint8_t slaveAddr, uint8_t fc, uint16_t startReg, uint16_t qty);
    
    void nextBaudRate();
    uint16_t calculateCRC(const uint8_t* buf, size_t len);
    void parseFrame(const uint8_t* frame, size_t len, BatteryPack* packs, SemaphoreHandle_t mutex);
};

extern RS485Sniffer Sniffer;

#endif // RS485_SNIFFER_H

