#pragma once
#include "IEncoder.h"
#include <Arduino.h>

class QuadratureEncoder : public IEncoder
{
private:
    uint8_t pinA, pinB;
    uint8_t a, b;
    bool isCountsDummy = false;

    volatile long counts;

    volatile uint8_t encoderState = 0;

    static constexpr int8_t QUAD_TABLE[16] = {
        0, -1, +1, 0,
        +1, 0, 0, -1,
        -1, 0, 0, +1,
        0, +1, -1, 0};

    // Fungsi ISR statis yang akan ditempatkan di IRAM
    static void IRAM_ATTR isrHandler(void *arg);

    // Fungsi internal untuk memproses logika arah
    void IRAM_ATTR handleInterrupt();

    long generateDummyCounts();

public:
    QuadratureEncoder(uint8_t a, uint8_t b);
    long getCounts() override;
    void reset() override;
    void begin() override;
    void setCountsDummy(bool isDummy);
};