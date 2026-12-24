#include <Arduino.h>

#include "../lib/Hardware/QuadratureEncoder.h"
#include "../include/robot_config.h"
#include "../lib/Diagnostic/HardwareTestRunner.h"
#include "../lib/Diagnostic/EncoderCpRTest.h"

constexpr TestCode ACTIVE_TEST_MODE = TestCode::ENCODER_CPR;

QuadratureEncoder encoder(CLK_PIN, DT_PIN);

EncoderCprTest testEncCpR(encoder);

const TestRegistryItem testRegistry[] = {
    { TestCode::ENCODER_CPR, &testEncCpR },
};

HardwareTestRunner testRunner(
    ACTIVE_TEST_MODE, 
    testRegistry, 
    sizeof(testRegistry) / sizeof(testRegistry[0])
);

void setup() {
  
  Serial.begin(115200);
  encoder.begin();
  testRunner.begin();
  // Serial.println("ESP32 Rotary Encoder Ready");
}

void loop() {
  // put your main code here, to run repeatedly:
  // long counts = encoder.getCounts();
  // Serial.printf("instant get count => %ld \n", counts);
  
  // delay(100);
}

