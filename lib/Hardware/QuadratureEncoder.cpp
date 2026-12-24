#include "QuadratureEncoder.h"

QuadratureEncoder::QuadratureEncoder(uint8_t pin_a, uint8_t pin_b)
    : pinA(pin_a), pinB(pin_b), counts(0)
{
}

void QuadratureEncoder::begin()
{
    pinMode(pinA, INPUT_PULLUP);
    pinMode(pinB, INPUT_PULLUP);

    // Initialize starting AB state before enabling interrupts
    a = digitalRead(pinA);
    b = digitalRead(pinB);
    encoderState = (a << 1) | b;

    // Melewatkan pointer 'this' sebagai argumen ke ISR
    attachInterruptArg(digitalPinToInterrupt(pinA), isrHandler, this, CHANGE);
    attachInterruptArg(digitalPinToInterrupt(pinB), isrHandler, this, CHANGE);
}

void IRAM_ATTR QuadratureEncoder::isrHandler(void *arg)
{
    // Casting argumen kembali ke tipe aslinya
    QuadratureEncoder *instance = static_cast<QuadratureEncoder *>(arg);
    instance->handleInterrupt();
}

void IRAM_ATTR QuadratureEncoder::handleInterrupt()
{
    // Logika 2X Quadrature Decoding
    a = digitalRead(pinA);
    b = digitalRead(pinB);

    uint8_t currentState = (a << 1) | b;
    uint8_t index = (encoderState << 2) | currentState;

    counts += QUAD_TABLE[index];
    encoderState = currentState;
}

long QuadratureEncoder::generateDummyCounts()
{
    long value = millis();
    return value;
}

void QuadratureEncoder::setCountsDummy(bool isDummy = false)
{
    isCountsDummy = isDummy;
}

long QuadratureEncoder::getCounts()
{
    // Nonaktifkan interupsi sejenak saat membaca variabel volatile multi-byte
    noInterrupts();
    int32_t value;
    if (isCountsDummy) {
        value = generateDummyCounts();
    } else {
        value = counts;
    }
    interrupts();
    return value;
}

void QuadratureEncoder::reset()
{
    noInterrupts();
    counts = 0;
    interrupts();
}