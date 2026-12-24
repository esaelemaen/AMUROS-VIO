#pragma once

#include <arduino.h>
#include "../arduino-mcp2515-master/mcp2515.h"
#include "CanDataProtocol.h"

#define STATUS_FLAGS_MACRO 0x01 // Status custom (Bit 0: 1=PID, 0=PWM)
#define VERBOSE 1

class CanMaster
{
private:
    MCP2515 &canMcp;

    // Variabel Kontrol & Target
    BroadcastPayload currentCommand = {MODE_EMERGENCY_STOP, 0, 0, 0, 0};
    ResponsePayload slaveResponses[3];
    bool slaveResponded[3] = {false, false, false};

    // Timing & State Machine
    unsigned long lastCycleTime = 0;
    const unsigned long CYCLE_INTERVAL_MS = 50; // Siklus kontrol 50 ms (20 Hz)
    const unsigned long REQ_TIMEOUT_US = 4000;  // Timeout polling per Slave 3 ms (3000 us)

    void setupHardwareFilter();

public:
    CanMaster(MCP2515& canMcp);
    void begin();
    void parseSerialCommands();
    void executeControlCycle(bool sendBroadcast, ResponsePayload (&responseBuffer)[3]);
    bool requestSlaveFeedback(uint32_t reqId, uint32_t expectedRespId, ResponsePayload &outPayload);
    void assignCommands(int16_t m1, int16_t m2, int16_t m3);
};