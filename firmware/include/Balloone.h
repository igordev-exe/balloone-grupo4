#ifndef BALLOONE_H
#define BALLOONE_H

#include "Motor.h"
#include "Led.h"

class Balloone {
private:
	Motor left_motor, right_motor;
	Led led;

public:
	Balloone(int pin1, int pin2, int pin3, int pin4, int pin5)
		: left_motor(pin1, pin2), right_motor(pin3, pin4), led(pin5) {}
	void forward() {
		Serial.print("Left Motor: ");
		left_motor.counter_clockwise();
		Serial.print("Right Motor: ");
		right_motor.clockwise();
	}
	void backward() {
		Serial.print("Left Motor: ");
		left_motor.clockwise();
		Serial.print("Right Motor: ");
		right_motor.counter_clockwise();
	}
	void rotate_clockwise() {
		Serial.print("Left Motor: ");
		left_motor.counter_clockwise();
		Serial.print("Right Motor: ");
		right_motor.counter_clockwise();
	}
	void rotate_counter_clockwise() {
		Serial.print("Left Motor: ");
		left_motor.clockwise();
		Serial.print("Right Motor: ");
		right_motor.clockwise();
	}
	void brake() {
		Serial.print("Left Motor: ");
		left_motor.brake();
		Serial.print("Right Motor: ");
		right_motor.brake();
	}
	void stop() {
		Serial.print("Left Motor: ");
		left_motor.stop();
		Serial.print("Right Motor: ");
		right_motor.stop();
	}
	void led_on() {
		led.on();
	}
	void led_blink() {
		led.blink();
	}
};

#endif
