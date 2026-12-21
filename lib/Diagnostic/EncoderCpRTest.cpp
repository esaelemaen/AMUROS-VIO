
#include "EncoderCprTest.h"
#include <stdlib.h>

EncoderCprTest::EncoderCprTest(IEncoder& enc, unsigned long timeoutMs, long threshold)
    : encoder(enc), stopTimeoutMs(timeoutMs), motionThresholdCounts(threshold) {}

const char* EncoderCprTest::getName() const {
    return "Encoder Count Per Rotation (Code 11)";
}

void EncoderCprTest::execute() {
    // encoder.begin();
    encoder.reset();
    long initialCounts = encoder.getCounts();
    long lastCounts = initialCounts;
    unsigned long lastMoveTime = millis();
    State currentState = State::WAIT_FOR_MOTION;

    Serial.println("[TEST 11] Siap. Silakan putar roda 1 revolusi penuh...");

    while (currentState != State::COMPLETED) {
        long currentCounts = encoder.getCounts();

        switch (currentState) {
            case State::WAIT_FOR_MOTION:
                // Tunggu hingga roda benar-benar diputar melewati batas noise
                if (labs(currentCounts - initialCounts) >= motionThresholdCounts) {
                    lastCounts = currentCounts;
                    lastMoveTime = millis();
                    currentState = State::MEASURING;
                    Serial.println("[TEST 11] Gerakan terdeteksi! Mengukur...");
                }
                break;

            case State::MEASURING:
                if (currentCounts != lastCounts) {
                    // Roda masih bergerak: perbarui posisi terakhir dan reset timer 5 detik
                    lastCounts = currentCounts;
                    lastMoveTime = millis();
                } else if (millis() - lastMoveTime >= stopTimeoutMs) {
                    // Tidak ada perubahan pulsa selama 5 detik
                    currentState = State::COMPLETED;
                }
                break;

            case State::COMPLETED:
                break;
        }

        // Beri jeda kecil agar Watchdog Timer (WDT) ESP32 tidak terpicu
        // vTaskDelay(pdMS_TO_Counts(10));
    }

    long totalDelta = lastCounts - initialCounts;
    Serial.println("----------------------------------------");
    Serial.printf("[HASIL TEST 11] Count Awal : %ld\n", initialCounts);
    Serial.printf("[HASIL TEST 11] Count Akhir: %ld\n", lastCounts);
    Serial.printf("[HASIL TEST 11] Total Counts: %ld (Absolut: %ld)\n", totalDelta, labs(totalDelta));
    Serial.println("----------------------------------------");
}
