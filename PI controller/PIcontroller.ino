#include <PID_v1.h>
#include <WiFi.h>
#include <PubSubClient.h>

#define encoder 35
#define pot 34
#define motorDC 23

// WiFi
const char *ssid = "Cornao"; // Enter your Wi-Fi name
const char *password = "sonic123";  // Enter Wi-Fi password
const char *mqtt_server = "192.168.15.151"; // Your Broker's IP

// MQTT Broker
//const char *mqtt_broker = "broker.emqx.io";
const char *topic = "esp32";
const char *mqtt_username = "emqx";
const char *mqtt_password = "public";
const int mqtt_port = 1883;

// PI controller
volatile int counter;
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

void increment () {
  counter++;
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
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


void setup() {
  Serial.begin(115200);
  // Connecting to a WiFi network
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi..");
  }
  Serial.println("Connected to the Wi-Fi network");
  //connecting to a mqtt broker
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  while (!client.connected()) {
    String client_id = "esp32-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public MQTT broker\n", client_id.c_str());
    if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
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


  pinMode(encoder, INPUT_PULLUP);
  pinMode(pot, INPUT);
  pinMode(motorDC, OUTPUT);
  myPID.SetOutputLimits(0, 255);
  myPID.SetMode(AUTOMATIC);
  attachInterrupt(digitalPinToInterrupt(encoder), increment, CHANGE);

}

void loop() {
  client.loop();
  //unsigned long currentMillis = millis();
  //speed = map(pot, 0, 1023, 0, 255);
  //Output = map(Output, 0, 255, 10, 255);

  // motor speed
  //if (previousRPM != rpm)
  //  previousRPM = rpm;
//    Serial.println(rpm);
  Setpoint = map(analogRead(pot), 0, 4095, 0, 1023);
  if (millis() - previousMillis >= interval) {
    detachInterrupt(0);
    Input = map(counter, 0, 53, 0, 1023);
    if (Setpoint < 5) {
      myPID.SetMode(MANUAL);
      Output = 0;
      rpm = 0;
    } else {
        myPID.SetMode(AUTOMATIC);
    }
    getRPM();
    // rpm, setpoint and input publish
    char msg[16];
    snprintf(msg, sizeof(msg), "%d", rpm);
    client.publish("esp32/motor/rpm", msg);
    //snprintf(msg, sizeof(msg), "%.0f", Setpoint);
    //client.publish("esp32/motor/setpoint", msg, true);
    //snprintf(msg, sizeof(msg), "%.0f", Input);
    //client.publish("esp32/motor/input", msg, true);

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
