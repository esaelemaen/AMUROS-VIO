#include "CanSlave.h"

CanSlave::CanSlave(MCP2515 &canMcp, uint8_t slaveId)
    : canMcp(canMcp), slaveId(slaveId)
{
}

void CanSlave::begin()
{

    myReqID = CAN_ID_REQ_S1 + (slaveId - 1);   // 0x101..0x103
    myRespID = CAN_ID_RESP_S1 + (slaveId - 1); // 0x201..0x203

    canMcp.reset();
    canMcp.setBitrate(CAN_SPEED_BITRATE, CAN_CLOCK_FREQ);
    setupSlaveFilter();
    canMcp.setNormalMode();

    currentFeedback.encoder_count = 0;
    currentFeedback.actual_rpm = 0;
    currentFeedback.status_flags = STATUS_FLAGS_MACRO;

    lastCmdTime = millis();
}

void CanSlave::setupSlaveFilter()
{
    canMcp.setConfigMode();

    // Mask 0 & Filter 0: Terima Broadcast Command (0x100)
    canMcp.setFilterMask(MCP2515::MASK0, false, 0x7FF);
    canMcp.setFilter(MCP2515::RXF0, false, CAN_ID_BROADCAST);

    // Mask 1 & Filter 2: Hanya terima Request untuk dirinya sendiri (0x100 + N)
    canMcp.setFilterMask(MCP2515::MASK1, false, 0x7FF);
    canMcp.setFilter(MCP2515::RXF2, false, myReqID);
}

void CanSlave::generateDummyData()
{
    static unsigned long lastUpdate = 0;
    if (millis() - lastUpdate >= 50)
    {
        // Update dummy data setiap 50 ms
        lastUpdate = millis();

        // Simulasi increment encoder pulsa kumulatif & RPM acak berfluctuasi
        int16_t dummyRPM = random(100, 300); // 10.0 s.d. 30.0 RPM
        currentFeedback.actual_rpm = dummyRPM * 10;
        currentFeedback.encoder_count += (dummyRPM / 2); // Kumulatif pulsa
    }
}

void CanSlave::handleIncomingCAN(BroadcastPayload &cmdBuffer, ResponsePayload &responseBuffer)
{

    struct can_frame rxFrame;

    if (canMcp.readMessage(&rxFrame) == MCP2515::ERROR_OK)
    {

        // A. Terima Broadcast Command (0x100)
        if (rxFrame.can_id == CAN_ID_BROADCAST && rxFrame.can_dlc == sizeof(BroadcastPayload))
        {
            memcpy(&receivedCmd, rxFrame.data, sizeof(BroadcastPayload));
            lastCmdTime = millis(); // Reset Watchdog timer

            // Ambil target spesifik untuk slave ini
            int16_t myTarget = 0;
            if (slaveId == 1)
                myTarget = receivedCmd.target_m1;
            else if (slaveId == 2)
                myTarget = receivedCmd.target_m2;
            else if (slaveId == 3)
                myTarget = receivedCmd.target_m3;

            // Reset Bit 1 (Watchdog Timeout Cleared)
            currentFeedback.status_flags &= ~(1 << 1);

            cmdBuffer = receivedCmd;

#if VERBOSE
            Serial.printf("[SLAVE %d] Rx Broadcast -> Mode: %d | Target: %d | Seq: %d\n",
                          slaveId, receivedCmd.mode, myTarget, receivedCmd.seq_num);

#endif

        }

        // B. Terima Request Feedback untuk Node Ini (0x101..0x103)
        else if (rxFrame.can_id == myReqID)
        {
            struct can_frame txFrame;
            txFrame.can_id = myRespID;
            txFrame.can_dlc = sizeof(ResponsePayload);

            // Tulis status_flags gabungan macro dan runtime
            uint8_t activeModeBit = (receivedCmd.mode == MODE_CLOSED_LOOP_PID) ? 1 : 0;
            currentFeedback.status_flags = (STATUS_FLAGS_MACRO & ~0x01) | activeModeBit;

            currentFeedback = responseBuffer;

            // Kirim Snapshot Feedback
            memcpy(txFrame.data, &currentFeedback, sizeof(ResponsePayload));
            canMcp.sendMessage(&txFrame);

#if VERBOSE
            Serial.printf("[SLAVE %d] Tx Response Sent -> Enc: %ld | RPM: %d\n",
                          slaveId, currentFeedback.encoder_count, currentFeedback.actual_rpm);

#endif

        }
    }
}

void CanSlave::checkWatchdog()
{

    if (millis() - lastCmdTime > WATCHDOG_TIMEOUT_MS)
    {                                             // 150 ms timeout
        currentFeedback.status_flags |= (1 << 1); // Set Bit 1: Watchdog Triggered
        currentFeedback.actual_rpm = 0;           // Motor berhenti
    } // comment : control motor dan set nilai feedback seharusnya bukan dalam class can. watchdog harus dipindah
}
