#ifndef ROBO_H
#define ROBO_H

#include "Motor.h"

class Ballone {
private: 
    Motor left_motor, right_motor;

public: 
    Ballone(int pin1, int pin2, int pin3, int pin4)
            : left_motor(pin1, pin2),
              right_motor(pin3, pin4) {}

void begin() {
    left_motor.begin();
    right_motor.begin();
