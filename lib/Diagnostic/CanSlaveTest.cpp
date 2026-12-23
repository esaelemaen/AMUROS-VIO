#include "CanSlaveTest.h"

CanSlaveTest::CanSlaveTest(CanSlave &can) : can(can)
{
}

const char* CanSlaveTest::getName() const {
    return "CAN-BUS Slave data traffic test (Code 21)";
}

void CanSlaveTest::execute() {
    can.begin();
    Serial.println("[TEST 21] Mulai menerima data CAN-BUS");
    for (;;) {

        response.actual_rpm = (response.actual_rpm + 1 >= 100) ? 100 : (response.actual_rpm + 1);

        // can.generateDummyData();
        can.handleIncomingCAN(cmd, response);
    }
}