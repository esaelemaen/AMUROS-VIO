#include "CanMasterTest.h"

CanMasterTest::CanMasterTest(CanMaster &can) : can(can)
{
}

const char *CanMasterTest::getName() const
{
    return "CAN-BUS Master data traffic test (Code 22)";
}

void CanMasterTest::execute()
{
    unsigned long currentMillis = millis();
    unsigned long prevMillis = currentMillis;
    unsigned long intervalCommands = 100;

    can.begin();
    cmd.mode = 1;

    for (;;)
    {
        // cmd
        // response[3]
        currentMillis = millis();

        if (currentMillis - prevMillis >= intervalCommands)
        {
            cmd.target_m1 = (cmd.target_m1 + 1 > 199)? cmd.target_m1 + 1 : 100;
            cmd.target_m2 = (cmd.target_m2 + 1 > 299)? cmd.target_m2 + 1 : 200;
            cmd.target_m3 = (cmd.target_m3 + 1 > 399)? cmd.target_m3 + 1 : 300;

            can.assignCommands(cmd.target_m1, cmd.target_m2, cmd.target_m3);

            can.executeControlCycle(true, response);
        }

        
    }
}