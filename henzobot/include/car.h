#ifndef CAR_H
#define CAR_H
#include "com.h"
#include <Arduino.h>

struct Car {
  uint8_t distance; // limit of 1m
  uint8_t speed;
  bool control; // open or closed loop
  bool startCar;
};

extern Car car;

//set open or closed loop
void initCAR();
void setCAR(uint8_t* distance, uint8_t* speed);
//void motionCAR();

// distance 1m
// menu open loop closed loop
// position, error, speed over time (graphic)

#endif