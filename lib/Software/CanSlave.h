#pragma once

#include <arduino.h>
#include "../arduino-mcp2515-master/mcp2515.h"
#include "CanDataProtocol.h"
#include "../interface/ITransceiver.h"

#define VERBOSE 1
#define STATUS_FLAGS_MACRO 0x01 // Status custom (Bit 0: 1=PID, 0=PWM)

class CanSlave : public ITransceiver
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

    void setupSlaveFilter();

public:
    CanSlave(MCP2515 &canMcp, uint8_t slaveId);
    void begin() override;
    void generateDummyData(); // pindah ke kode baru,
    void handleIncomingCAN(BroadcastPayload &buffer, ResponsePayload &responseBuffer);
    void checkWatchdog(); //pindah ke kode baru
};