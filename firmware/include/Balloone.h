#ifndef Balloone_H
#define Balloone_H
#include <Arduino.h>

struct Balloone {
	void forward() {
		Serial.println("Forward");
	}
	void backward() {
		Serial.println("Backward");
	}
	void clockwise(){
		Serial.println("Clockwise");
	}
	void counter_clockwise(){
		Serial.println("Counter Clockwise");
	}
	void brake(){
		Serial.println("Brake");
	}
	void blink(){
		Serial.println("Led Blink");
	}
};

#endif
