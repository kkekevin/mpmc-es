#ifndef MOTOR_H
#define MOTOR_H

#include <PID_v1.h>
#include <WiFi.h>
#include <PubSubClient.h>

constexpr uint8_t ENCODER_PIN = 32;
constexpr uint8_t MOTOR_DC_PIN = 25;

// PID controller
extern volatile uint8_t counter;
extern double Setpoint, Input, Output;
extern double Kp, Ki, Kd; //kp = 0.1, ki = 0.08

extern WiFiClient espClient;
extern PubSubClient client;
extern PID myPID;

uint16_t getRPM (const uint16_t interval);

#endif