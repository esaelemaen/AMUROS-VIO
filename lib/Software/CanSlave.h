#pragma once

#include <arduino.h>
#include "../arduino-mcp2515-master/mcp2515.h"
#include "CanDataProtocol.h"

#define STATUS_FLAGS_MACRO 0x01 // Status custom (Bit 0: 1=PID, 0=PWM)

class CanSlave
{
private:
    MCP2515 &canMcp;
    uint8_t slaveId;

    // Variabel State Slave
    BroadcastPayload receivedCmd;
    ResponsePayload currentFeedback;

    unsigned long lastCmdTime = 0;
    const unsigned long WATCHDOG_TIMEOUT_MS = 150; // Safety Watchdog 150 ms

    // ID Dynamic sesuai Node ID
    uint32_t myReqID;
    uint32_t myRespID;

public:
    CanSlave(MCP2515 &canMcp, uint8_t slaveId);
    void begin();
    void setupSlaveFilter();
    void generateDummyData(); // pindah ke kode baru, 
    void handleIncomingCAN();
    void checkWatchdog();
};