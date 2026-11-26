#include "util.h"

volatile uint8_t counter = 0;
int rpm, previousRPM, speed;
double Setpoint, Input, Output;
double Kp = 0.1, Ki = 0.083, Kd = 0; //kp = 0.1, ki = 0.08
unsigned long previousMillis = 0;
const int interval = 500;

WiFiClient espClient;
PubSubClient client(espClient);
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

void getRPM () {
  rpm = counter * 60000 / (interval * 20);
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  if (strcmp(topic, "esp32/motor/setpoint/cmd") == 0) {
    Setpoint = message.toFloat();

    Serial.print("New Setpoint: ");
    Serial.println(Setpoint);
  }

  if (strcmp(topic, "esp32/motor/kp") == 0) {
    Kp = message.toFloat();
    myPID.SetTunings(Kp, Ki, Kd);
    Serial.print("New Kp: ");
    Serial.println(Kp);
  }

  if (strcmp(topic, "esp32/motor/ki") == 0) {
    Ki = message.toFloat();
    myPID.SetTunings(Kp, Ki, Kd);
    Serial.print("New Ki: ");
    Serial.println(Ki);
  }
}

void publishTelemetry() {
  if (!client.connected()) 
    return;

  char msg[24];

  // RPM
  snprintf(msg, sizeof(msg), "%d", rpm);
  client.publish("esp32/motor/rpm", msg);
  // Setpoint
  snprintf(msg, sizeof(msg), "%.0f", Setpoint);
  client.publish("esp32/motor/setpoint", msg, true);
  // Input
  snprintf(msg, sizeof(msg), "%.0f", Input);
  client.publish("esp32/motor/input", msg, true);
  // PID Output
  snprintf(msg, sizeof(msg), "%.0f", Output);
  client.publish("esp32/motor/output", msg, true);
}
