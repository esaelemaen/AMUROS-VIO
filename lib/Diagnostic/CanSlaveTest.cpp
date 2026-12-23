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
        can.generateDummyData();
        can.handleIncomingCAN(cmd, response);
    }
}