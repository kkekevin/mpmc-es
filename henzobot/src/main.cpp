#include <Arduino.h>
#include "motor.h"
#include "certs.h"
#include "com.h"

constexpr uint16_t interval = 500;

void IRAM_ATTR onEncoderPulse () {
  portENTER_CRITICAL_ISR(&timerMux);
  counter = counter + 1;
  portEXIT_CRITICAL_ISR(&timerMux);
}

void setup() {
  Serial.begin(115200);
  initWiFi(); // Connecting to a WiFi network
  connectMQTT(); // Connecting to a mqtt broker

  pinMode(ENCODER_PIN, INPUT_PULLUP);
  pinMode(MOTOR_DC_PIN, OUTPUT);
  pinMode(HBRIDGE_ENABLE_PIN, OUTPUT);
  digitalWrite(HBRIDGE_ENABLE_PIN, HIGH);

  myPID.SetOutputLimits(0, 255);
  myPID.SetMode(AUTOMATIC);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN), onEncoderPulse, CHANGE);
}

void loop() {
  static unsigned long previousMillis = 0;
  // Output = map(Output, 0, 255, 10, 255);
  if (!client.connected())
    connectMQTT();
  client.loop();
  
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    updateMotorControl();
    publishTelemetry(interval);
    previousMillis = millis();
  }

  myPID.Compute();
  analogWrite(MOTOR_DC_PIN, static_cast<uint8_t>(Output));
}

// distance 1m
// menu open loop closed loop
// position, error, speed over time (graphic)


