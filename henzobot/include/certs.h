#ifndef CERTS_H
#define CERTS_H

// WiFi
static constexpr char *ssid = ""; // Enter your Wi-Fi name
static constexpr char *password = "";  // Enter Wi-Fi password
static constexpr char *mqtt_server = ""; // Your Broker's IP

// MQTT Broker
//const char *mqtt_broker = "broker.emqx.io";
static constexpr char *topic = "esp32";
// const char *mqtt_username = "emqx";
// const char *mqtt_password = "public";
static constexpr int mqtt_port = 1883;

#endif