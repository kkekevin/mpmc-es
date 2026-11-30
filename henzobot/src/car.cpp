#include "car.h"

Car car;

// struct {
//   uint8_t distance; // limit of 1m
//   uint8_t speed;
//   bool control; // open or closed loop
//   bool startCar;
// };

void initCAR() {

  receivedMsg = false;
  car.distance = 0;
  car.startCar = false;
  static unsigned long previousMillis = 0;

  double previousSetpoint = Setpoint;
  while (previousSetpoint == Setpoint) {
    delay(100);
    client.loop();
  }

  setCAR(&car.distance, &car.speed);
  Serial.print(car.speed);
  balanceMotorControl(car.speed);
  while (counter < car.distance) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= 500) {
      Serial.println(counter);
      previousMillis = millis();
    }
  }
  balanceMotorControl(0);
  
  counter = 0;
  Serial.println("DONE!");
}

void setCAR(uint8_t* distance, uint8_t* speed) {
  while (!receivedMsg) {
    client.loop();
    delay(100);
    // distance = 200;
    // speed = 200;
  }
  // implement variables coming from mqtt (ok button)
}
