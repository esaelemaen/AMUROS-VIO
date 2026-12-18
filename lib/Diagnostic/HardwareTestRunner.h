#pragma once
#include "ITestCase.h"
#include <Arduino.h>

enum class TestCode : int {
    NONE = 0,               // Mode normal (kode utama berjalan)
    ENCODER_CPR = 11,     // Tes Count per Rotation Encoder Roda 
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
