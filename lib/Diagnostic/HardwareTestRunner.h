#pragma once
#include "ITestCase.h"
#include <Arduino.h>

enum class TestCode : int {
    NONE = 0,               // Mode normal (kode utama berjalan)
    ENCODER_CPR = 11,     // Tes Count per Rotation Encoder Roda 
    CAN_SLAVE_TRAFFIC = 21, // Tes traffic data CAN-BUS di slave
    CAN_MASTER_TRAFFIC = 22, // Tes traffic data CAN-BUS di master
};

struct TestRegistryItem {
    TestCode code;
    ITestCase* testCase;
};

class HardwareTestRunner {
private:
    TestCode selectedCode;
    const TestRegistryItem* registry;
    size_t registryCount;

public:
    HardwareTestRunner(TestCode code, const TestRegistryItem* items, size_t count);
    void begin();
};
