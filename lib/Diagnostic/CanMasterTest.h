#pragma once
#include <arduino.h>
#include "../Interface/ITransceiver.h"
#include "ITestCase.h"
#include "../Software/CanMaster.h"
#include "../Software/CanDataProtocol.h"

class CanMasterTest : public ITestCase
{
private:
    BroadcastPayload cmd = {MODE_EMERGENCY_STOP, 100, 200, 300, 0};
    ResponsePayload response[3];

    CanMaster &can;
public:
    CanMasterTest(CanMaster &can);
    const char *getName() const override;
    void execute() override;
};