#include "motor.h"

volatile uint8_t counter = 0;
double Setpoint, Input, Output;
double Kp = 0.1, Ki = 0.083, Kd = 0; //kp = 0.1, ki = 0.08

WiFiClient espClient;
PubSubClient client(espClient);
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

uint16_t getRPM (const uint16_t interval) {
  return counter * 60000 / (interval * 20);
}
