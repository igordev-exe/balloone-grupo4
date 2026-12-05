#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

class Motor {
private: 
    int pin1, int pin2; 

public: 
    Motor(int p1, int p2) { 
        pin1 = p1;
        pin2 = p2;
    }
void begin() {
    pinMode(pin1, OUTPUT);
    pinMode(pin2, OUTPUT);
    stop();
    }

void rotate_clockwise() {
    digitalWrite(pin1, HIGH);
    digitalWrite(pin2, LOW);
    }

void rotate_counter_clockwise() {
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, HIGH);
    }

void brake() {
    digitalWrite(pin1, HIGH);
    digitalWrite(pin2, HIGH);
    }

void stop() {
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, LOW);
    }
};

#endif
