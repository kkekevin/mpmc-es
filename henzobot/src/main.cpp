#include "motor.h"
#include "certs.h"
#include "com.h"

const uint16_t interval = 500;

void IRAM_ATTR increment () {
  counter = counter + 1;
}

void setup() {
  Serial.begin(9600);
  // Connecting to a WiFi network
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println(F("Connecting to WiFi.."));
  }
  Serial.println(F("Connected to the Wi-Fi network"));
  Serial.print(F("ESP32 IP: "));
  Serial.println(WiFi.localIP());
  
  // Connecting to a mqtt broker
  connectMQTT();
  // Publish and subscribe
  client.publish(topic, "Hi, I'm ESP32 ^^");
  client.subscribe(topic);
  client.subscribe("esp32/motor/kp");
  client.subscribe("esp32/motor/ki");
  client.subscribe("esp32/motor/kd");
  client.subscribe("esp32/motor/setpoint/cmd");
  
  pinMode(ENCODER_PIN, INPUT_PULLUP);
  pinMode(MOTOR_DC_PIN, OUTPUT);
  pinMode(27, OUTPUT); // the digital output for H-bridge
  digitalWrite(27, HIGH);
  myPID.SetOutputLimits(0, 255);
  myPID.SetMode(AUTOMATIC);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN), increment, CHANGE);
}

void loop() {
  static unsigned long previousMillis = 0;
  client.loop();
  // Output = map(Output, 0, 255, 10, 255);

  if (millis() - previousMillis >= interval) {
    detachInterrupt(0);
    Input = map(counter, 0, 43, 0, 1023);
    if (Setpoint < 5) {
      myPID.SetMode(MANUAL);
      Output = 0;
    } else {
        myPID.SetMode(AUTOMATIC);
    }
    // getRPM(&interval);
    publishTelemetry(interval);

    counter = 0;
    previousMillis = millis();
    attachInterrupt(digitalPinToInterrupt(ENCODER_PIN), increment, CHANGE);
  }
  myPID.Compute();
  analogWrite(MOTOR_DC_PIN, Output);

}

// distance 1m
// menu open loop closed loop
// position, error, speed over time (graphic)


