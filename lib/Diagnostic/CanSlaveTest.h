#pragma once
#include <arduino.h>
#include "../Interface/ITransceiver.h"
#include "ITestCase.h"
#include "../Software/CanSlave.h"
#include "../Software/CanDataProtocol.h"

class CanSlaveTest : public ITestCase
{
private:
    BroadcastPayload cmd;
    ResponsePayload response;
    CanSlave &can;
public:
    CanSlaveTest(CanSlave &can);
    const char *getName() const override;
    void execute() override;
};