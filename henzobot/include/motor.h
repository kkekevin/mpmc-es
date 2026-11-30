#ifndef MOTOR_H
#define MOTOR_H

#include <PID_v1.h>
#include <WiFi.h>
#include <PubSubClient.h>

constexpr uint8_t ENCODER_PIN = 32;
constexpr uint8_t MOTOR_DC_PIN = 25;
constexpr uint8_t MOTOR_DC1_PIN = 26;
constexpr uint8_t HBRIDGE_ENABLE_PIN = 27;
constexpr uint16_t MAX_PULSES_PER_INTERVAL = 43;
constexpr double SETPOINT_DEADBAND = 5.0;

// PID controller
extern volatile uint8_t counter;
extern double Setpoint, Input, Output;
extern double Kp, Ki, Kd; //kp = 0.1, ki = 0.08

extern WiFiClient espClient;
extern PubSubClient client;
extern PID myPID;

// Spinlock for thread-safe ISR counter access on ESP32
extern portMUX_TYPE timerMux;

uint16_t getRPM (const uint16_t interval);
void updateMotorControl();
void balanceMotorControl(uint8_t value);

#endif