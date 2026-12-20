#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <Arduino.h>

// 1. Parameter Fisik & CAN ID Specification
#define CAN_SPEED_BITRATE   CAN_500KBPS   // Bitrate CAN 500 kbps
#define CAN_CLOCK_FREQ      MCP_8MHZ      // Sesuaikan dengan kristal modul MCP2515 (MCP_8MHZ atau MCP_16MHZ)

#define CAN_ID_BROADCAST    0x100         // Master -> All Slaves (Broadcast Command)
#define CAN_ID_REQ_S1       0x101         // Master -> Slave 1 (Request Feedback)
#define CAN_ID_REQ_S2       0x102         // Master -> Slave 2 (Request Feedback)
#define CAN_ID_REQ_S3       0x103         // Master -> Slave 3 (Request Feedback)

#define CAN_ID_RESP_S1      0x201         // Slave 1 -> Master (Response Feedback)
#define CAN_ID_RESP_S2      0x202         // Slave 2 -> Master (Response Feedback)
#define CAN_ID_RESP_S3      0x203         // Slave 3 -> Master (Response Feedback)

// 2. Mode Operasi Robot
enum RobotMode : uint8_t {
    MODE_EMERGENCY_STOP = 0,
    MODE_OPEN_LOOP_PWM  = 1,
    MODE_CLOSED_LOOP_PID = 2
};

// 3. Struktur Payload Broadcast Command (0x100, DLC = 8)
#pragma pack(push, 1)
struct BroadcastPayload {
    uint8_t mode;        // 0: E-Stop, 1: PWM, 2: PID
    int16_t target_m1;   // Target Motor 1 (PWM / RPM * 10)
    int16_t target_m2;   // Target Motor 2 (PWM / RPM * 10)
    int16_t target_m3;   // Target Motor 3 (PWM / RPM * 10)
    uint8_t seq_num;     // Sequence counter (0-255 wrap-around)
};

// 4. Struktur Payload Response Feedback (0x201..0x203, DLC = 7)
struct ResponsePayload {
    int32_t encoder_count; // Cumulative encoder count
    int16_t actual_rpm;    // RPM * 10
    uint8_t status_flags;  // Bit0: Active Mode, Bit1: Watchdog Timeout
};
#pragma pack(pop)

#endif // PROTOCOL_H
