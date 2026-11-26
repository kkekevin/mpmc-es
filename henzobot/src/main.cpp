#include "util.h"
#include "certs.h"

void IRAM_ATTR increment () {
  counter = counter + 1;
}

void setup() {
  Serial.begin(9600);
  // Connecting to a WiFi network
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi..");
  }
  Serial.println("Connected to the Wi-Fi network");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
  
  // Connecting to a mqtt broker
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  while (!client.connected()) {
    String client_id = "esp32-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public MQTT broker\n", client_id.c_str());
    if (client.connect(client_id.c_str())) {
      Serial.println("Public EMQX MQTT broker connected");
    } else {
      Serial.print("failed with state ");
      Serial.print(client.state());
      delay(2000);
    }
  }
  // Publish and subscribe
  client.publish(topic, "Hi, I'm ESP32 ^^");
  client.subscribe(topic);
  client.subscribe("esp32/motor/kp");
  client.subscribe("esp32/motor/ki");
  client.subscribe("esp32/motor/kd");
  client.subscribe("esp32/motor/setpoint/cmd");

  pinMode(encoder, INPUT_PULLUP);
  pinMode(motorDC, OUTPUT);
  pinMode(27, OUTPUT); // the digital output for H-bridge
  digitalWrite(27, HIGH);
  myPID.SetOutputLimits(0, 255);
  myPID.SetMode(AUTOMATIC);
  attachInterrupt(digitalPinToInterrupt(encoder), increment, CHANGE);
}

void loop() {
  client.loop();
  //speed = map(pot, 0, 1023, 0, 255);
  Output = map(Output, 0, 255, 10, 255);

  // motor speed
  // if (previousRPM != rpm)
  //  previousRPM = rpm;
  //  Serial.println(rpm);
  //Setpoint = map(analogRead(pot), 0, 4095, 0, 1023);
  if (millis() - previousMillis >= interval) {
    detachInterrupt(0);
    Input = map(counter, 0, 43, 0, 1023);
    if (Setpoint < 5) {
      myPID.SetMode(MANUAL);
      Output = 0;
      rpm = 0;
    } else {
        myPID.SetMode(AUTOMATIC);
    }
    getRPM();
    publishTelemetry();
    Serial.print(Setpoint);
    Serial.print(" ");
    Serial.print(Input);
    Serial.print(" ");
    Serial.print(rpm);
    Serial.print(" ");
    Serial.print(Output);
    Serial.println(" ");
    counter = 0;
    previousMillis = millis();
    attachInterrupt(digitalPinToInterrupt(encoder), increment, CHANGE);
  }
  myPID.Compute();
  analogWrite(motorDC, Output);

}

