#pragma once
#include "ITestCase.h"
#include "../Interface/IEncoder.h"
#include <arduino.h>


class EncoderCprTest : public ITestCase {
private:
    IEncoder& encoder;
    const unsigned long stopTimeoutMs;
    const long motionThresholdCounts;

    enum class State {
        WAIT_FOR_MOTION,
        MEASURING,
        COMPLETED
    };

public:
    EncoderCprTest(IEncoder& enc, unsigned long timeoutMs = 5000, long threshold = 5);
    const char* getName() const override;
    void execute() override;
};