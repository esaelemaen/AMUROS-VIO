#include "CanMaster.h"

CanMaster::CanMaster(MCP2515 &canMcp)
    : canMcp(canMcp)
{
}

void CanMaster::begin()
{
    canMcp.reset();
    canMcp.setBitrate(CAN_SPEED_BITRATE, CAN_CLOCK_FREQ);
    setupHardwareFilter();
    canMcp.setNormalMode();
}

void CanMaster::setupHardwareFilter()
{
    canMcp.setConfigMode();
    // Master hanya meloloskan ID 0x200–0x20F ke buffer SPI
    canMcp.setFilterMask(MCP2515::MASK0, false, 0x7F0);
    canMcp.setFilterMask(MCP2515::MASK1, false, 0x7F0);

    canMcp.setFilter(MCP2515::RXF0, false, 0x200);
    canMcp.setFilter(MCP2515::RXF1, false, 0x200);
    canMcp.setFilter(MCP2515::RXF2, false, 0x200);
    canMcp.setFilter(MCP2515::RXF3, false, 0x200);
    canMcp.setFilter(MCP2515::RXF4, false, 0x200);
    canMcp.setFilter(MCP2515::RXF5, false, 0x200);
}

void CanMaster::parseSerialCommands()
{
}

void CanMaster::executeControlCycle(bool sendBroadcast, ResponsePayload (&responseBuffer)[3])
{
    unsigned long tStartCycle = micros();

    // STEP 1: Broadcast Command (0x100) jika diaktifkan
    if (sendBroadcast)
    {
        struct can_frame txFrame;
        txFrame.can_id = CAN_ID_BROADCAST;
        txFrame.can_dlc = sizeof(BroadcastPayload);

        currentCommand.seq_num++; // Increment sequence counter
        memcpy(txFrame.data, &currentCommand, sizeof(BroadcastPayload));

        canMcp.sendMessage(&txFrame);
        delay(5);
    }

    // STEP 2–4: Request & Receive Feedback dari Slave 1, 2, 3
    uint32_t reqIDs[3] = {CAN_ID_REQ_S1, CAN_ID_REQ_S2, CAN_ID_REQ_S3};
    uint32_t respIDs[3] = {CAN_ID_RESP_S1, CAN_ID_RESP_S2, CAN_ID_RESP_S3};

    for (int i = 0; i < 3; i++)
    {
        slaveResponded[i] = requestSlaveFeedback(reqIDs[i], respIDs[i], slaveResponses[i]);
        responseBuffer[i] = slaveResponses[i];
    }

    unsigned long tElapsedUs = micros() - tStartCycle;

#if VERBOSE
    // Output Telemetri Performa CAN Bus
    Serial.printf("[BUS PERF] Siklus Selesai dlm %lu us | S1: %s | S2: %s | S3: %s\n",
                  tElapsedUs,
                  slaveResponded[0] ? "OK" : "TIMEOUT",
                  slaveResponded[1] ? "OK" : "TIMEOUT",
                  slaveResponded[2] ? "OK" : "TIMEOUT");

#endif

    for (int i = 0; i < 3; i++)
    {
        if (slaveResponded[i])
        {
#if VERBOSE
            Serial.printf("  -> S%d: Enc=%ld, RPM=%.1f, Status=0x%02X\n",
                          i + 1, slaveResponses[i].encoder_count,
                          slaveResponses[i].actual_rpm / 10.0, slaveResponses[i].status_flags);
#endif
        }
    }
}

bool CanMaster::requestSlaveFeedback(uint32_t reqId, uint32_t expectedRespId, ResponsePayload &outPayload)
{
    struct can_frame frame;
    frame.can_id = reqId;
    frame.can_dlc = 0; // Payload DLC = 0

    canMcp.sendMessage(&frame);

    unsigned long tReq = micros();
    while (micros() - tReq < REQ_TIMEOUT_US)
    { // Timeout 3 ms
        if (canMcp.readMessage(&frame) == MCP2515::ERROR_OK)
        {
            if (frame.can_id == expectedRespId && frame.can_dlc == sizeof(ResponsePayload))
            {
                memcpy(&outPayload, frame.data, sizeof(ResponsePayload));
                return true; // Sukses menerima respon
            }
        }
    }
    return false; // Timeout
}

void CanMaster::assignCommands(int16_t m1, int16_t m2, int16_t m3)
{
    currentCommand.target_m1 = m1;
    currentCommand.target_m2 = m2;
    currentCommand.target_m3 = m3;
}