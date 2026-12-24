#include "..\..\lib\Diagnostic\CanMasterTest.h"
#include "..\..\lib\Diagnostic\HardwareTestRunner.h"
#include "..\..\lib\Software\CanMaster.h"
#include "..\..\lib\arduino-mcp2515-master\mcp2515.h"
#include "..\..\include\robot_config.h"

MCP2515 mcpCan(MCP2515_CS_PIN);
CanMaster can(mcpCan);
CanMasterTest canTest(can);

constexpr TestCode ACTIVE_TEST_MODE = TestCode::CAN_MASTER_TRAFFIC;


const TestRegistryItem testRegistry[] = {
    { TestCode::CAN_MASTER_TRAFFIC, &canTest},

};

HardwareTestRunner testRunner(
    ACTIVE_TEST_MODE, 
    testRegistry, 
    sizeof(testRegistry) / sizeof(testRegistry[0])
);

void setup() {
    Serial.begin(115200);
    testRunner.begin();
}

void loop() {

}