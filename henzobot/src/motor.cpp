#include "motor.h"

volatile uint8_t counter = 0;
double Setpoint, Input, Output;
double Kp = 0.102, Ki = 0.1569, Kd = 0.01658; //ku = 0.17 pu = 1.3

portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

WiFiClient espClient;
PubSubClient client(espClient);
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

uint16_t getRPM (const uint16_t interval) {
  return counter * 60000 / (interval * 20);
}

void updateMotorControl() { 
  portENTER_CRITICAL(&timerMux);
  uint8_t pulses = counter;
  counter = 0;
  portEXIT_CRITICAL(&timerMux);
  
  Input = map(pulses, 0, MAX_PULSES_PER_INTERVAL, 0, 1023);
  
  if (Setpoint < SETPOINT_DEADBAND) {
    myPID.SetMode(MANUAL);
    Output = 0;
  } else {
    myPID.SetMode(AUTOMATIC);
  }
}

void balanceMotorControl(uint8_t value) {
  analogWrite(MOTOR_DC_PIN, value * 1.3);
  analogWrite(MOTOR_DC1_PIN, value);
}
