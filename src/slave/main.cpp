#include <Arduino.h>

#include "../lib/Hardware/QuadratureEncoder.h"
#include "../include/robot_config.h"
#include "../lib/Diagnostic/HardwareTestRunner.h"
#include "../lib/Diagnostic/EncoderCpRTest.h"

#include "..\..\lib\Diagnostic\CanSlaveTest.h"
#include "..\..\lib\Software\CanSlave.h"
#include "..\..\lib\arduino-mcp2515-master\mcp2515.h"

#define SLAVE_ID 1      // 1 | 2 | 3

MCP2515 mcpCan(MCP2515_CS_PIN);
CanSlave can(mcpCan, SLAVE_ID);
CanSlaveTest canTest(can);

constexpr TestCode ACTIVE_TEST_MODE = TestCode::CAN_SLAVE_TRAFFIC;

QuadratureEncoder encoder(CLK_PIN, DT_PIN);

EncoderCprTest testEncCpR(encoder);

const TestRegistryItem testRegistry[] = {
    { TestCode::ENCODER_CPR, &testEncCpR },
    { TestCode::CAN_SLAVE_TRAFFIC, &canTest},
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
  // put your main code here, to run repeatedly:

}

