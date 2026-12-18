#include "HardwareTestRunner.h"

HardwareTestRunner::HardwareTestRunner(TestCode code, const TestRegistryItem* items, size_t count)
    : selectedCode(code), registry(items), registryCount(count) {}

void HardwareTestRunner::begin() {
    // Jika mode NONE, langsung keluar dari begin() agar kode utama robot berjalan normal
    if (selectedCode == TestCode::NONE) {
        return;
    }

    Serial.println("\n=== HARDWARE DIAGNOSTIC MODE AKTIF ===");
    bool testFound = false;

    for (size_t i = 0; i < registryCount; i++) {
        if (registry[i].code == selectedCode && registry[i].testCase != nullptr) {
            Serial.printf("Menjalankan: %s\n", registry[i].testCase->getName());
            registry[i].testCase->execute();
            testFound = true;
            break;
        }
    }

    if (!testFound) {
        Serial.printf("[ERROR] Kode tes %d tidak terdaftar!\n", static_cast<int>(selectedCode));
    }

    Serial.println("=== TESTING SELESAI. KODE UTAMA DIHENTIKAN (RESET ESP32 UNTUK ULANG) ===");
    
    // Kunci eksekusi di sini agar setup() tidak lanjut membuat FreeRTOS task kontrol
    while (true) {
        vTaskDelay(pdMS_TO_TICKS(3000));
        Serial.println("=== TESTING SELESAI. KODE UTAMA DIHENTIKAN (RESET ESP32 UNTUK ULANG) ===");
    }
}
