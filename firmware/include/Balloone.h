#ifndef BALLONE_H
#define BALLONE_H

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
    }
void forward() {
    left_motor.forward();
    right_motor.forward();
    }
void backwards() {
    left_motor.backwards();
    right_motor.backwards();
    }
void rotate_clockwise() {
    left_motor.rotate_clockwise();
    right_motor.rotate_clockwise();
    }
void rotate_counter_clockwise() {
    left_motor.rotate_counter_clockwise();
    right_motor.rotate_counter_clockwise();
    }
void brake() {
    left_motor.brake();
    right_motor.brake();
    }
void stop() {
    left_motor.stop();
    right_motor.stop();
    }
};

#endif
