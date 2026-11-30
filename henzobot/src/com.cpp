#include "com.h"

void initWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println(F("Connecting to WiFi.."));
  }
  Serial.print(F("Connected. ESP32 IP: "));
  Serial.println(WiFi.localIP());
}

void subscribeTopics() {
  client.publish(topic, "Hi, I'm ESP32 ^^");
  client.subscribe(topic);
  client.subscribe("esp32/motor/kp");
  client.subscribe("esp32/motor/ki");
  client.subscribe("esp32/motor/kd");
  client.subscribe("esp32/motor/setpoint/cmd");
}

void connectMQTT () {
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  char client_id[32];
  snprintf(client_id, sizeof(client_id), "esp32-client-%s", WiFi.macAddress().c_str());
  
  while (!client.connected()) {
    Serial.printf("The client %s connects to the public MQTT broker\n", client_id);
    if (client.connect(client_id)) {
      Serial.println(F("Public EMQX MQTT broker connected"));
    } else {
      Serial.print(F("failed with state "));
      Serial.print(client.state());
      delay(2000);
    }
  }
  subscribeTopics();
}

void callback(char* topic, byte* payload, unsigned int length) {
  char buf[32];
  unsigned int copyLen = (length < sizeof(buf) - 1) ? length : (sizeof(buf) - 1);
  memcpy(buf, payload, copyLen);
  buf[copyLen] = '\0';
  float val = atof(buf);
  
  if (strcmp(topic, "esp32/motor/setpoint/cmd") == 0) {
    Setpoint = val;
    Serial.print("New Setpoint: ");
    Serial.println(Setpoint);
  } else if (strcmp(topic, "esp32/motor/kp") == 0) {
    Kp = val;
    Serial.print("New Kp: ");
    Serial.println(Kp);
    myPID.SetTunings(Kp, Ki, Kd);
  } else if (strcmp(topic, "esp32/motor/ki") == 0) {
    Ki = val;
    Serial.print("New Ki: ");
    Serial.println(Ki);
    myPID.SetTunings(Kp, Ki, Kd);
  } else if (strcmp(topic, "esp32/motor/kd") == 0) {
    Kd = val;
    Serial.print("New Kd: ");
    Serial.println(Ki);
    myPID.SetTunings(Kp, Ki, Kd);
  }
  receivedMsg = true;
}

void publishTelemetry(const uint16_t interval) {
  if (!client.connected()) 
    return;

  uint16_t rpm = getRPM(interval);
  char msg[16];

  // RPM
  snprintf(msg, sizeof(msg), "%u", rpm);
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

  Serial.print(Setpoint);
  Serial.print(" ");
  Serial.print(Input);
  Serial.print(" ");
  Serial.print(rpm);
  Serial.print(" ");
  Serial.print(Output);
  Serial.println(" ");

}
