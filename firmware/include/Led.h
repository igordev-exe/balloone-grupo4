#ifndef Led_H
#define Led_H

#include <Arduino.h>
#define Interval_Led 1500

struct Led {
	int pin;
	unsigned long last = 0;
	bool state = LOW;
	Led(int pin1) : pin(pin1){
		pinMode(pin, OUTPUT);
		digitalWrite(pin, LOW);
	}
	void on(){
		digitalWrite(pin, HIGH);
	}
	void blink(){
		if(millis() - last >= Interval_Led){
			state = !state;
			digitalWrite(pin, state);
			last = millis();
		}
		Serial.print("Led State: ");
		Serial.println(state ? "High":"Low");
	}
};


#endif
