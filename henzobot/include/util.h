#ifndef UTIL_H
#define UTIL_H

#include <PID_v1.h>
#include <WiFi.h>
#include <PubSubClient.h>

#define encoder 35
#define motorDC 25

// PI controller
extern volatile uint8_t counter;
extern int rpm, previousRPM, speed;
extern double Setpoint, Input, Output;
extern double Kp, Ki, Kd; //kp = 0.1, ki = 0.08
extern unsigned long previousMillis;
extern const int interval;

extern WiFiClient espClient;
extern PubSubClient client;
extern PID myPID;

void getRPM ();
void callback(char* topic, byte* payload, unsigned int length);
void publishTelemetry();

#endif