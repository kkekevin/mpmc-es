#ifndef COM_H
#define COM_H

#include <PubSubClient.h>
#include "motor.h"
#include "certs.h"

bool receivedMsg;

void initWiFi();
void connectMQTT();
void subscribeTopics();
void callback (char* topic, byte* payload, unsigned int length);
void publishTelemetry(const uint16_t interval);

#endif
