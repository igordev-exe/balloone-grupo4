#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

class Motor {
private:
    int pin1, pin2;

public:
    Motor(int p1, int p2) : pin1(p1), pin2(p2) {
        pinMode(pin1, OUTPUT);
        pinMode(pin2, OUTPUT);
        digitalWrite(pin1, LOW);
        digitalWrite(pin2, LOW);
		}
    void clockwise() {
        digitalWrite(pin1, HIGH);
        digitalWrite(pin2, LOW);
				Serial.println("clockwise");
    }
    void counter_clockwise() {
        digitalWrite(pin1, LOW);
        digitalWrite(pin2, HIGH);
				Serial.println("counter_clockwise");
    }
    void brake() {
        digitalWrite(pin1, HIGH);
        digitalWrite(pin2, HIGH);
				Serial.println("break");
    }
    void stop() {
        digitalWrite(pin1, LOW);
        digitalWrite(pin2, LOW);
				Serial.println("stop");
    }
};

#endif
