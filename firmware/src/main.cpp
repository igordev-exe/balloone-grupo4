#include <Arduino.h>
#include "Balloone.h"
#include "Rede.h"

Balloone balloone;

void setup(){
	Serial.begin(115200);
	Serial.println(Rede_Init(balloone) ? "Access Point Created":"Connection Failed");
}

void loop(){
	if(not WiFi.softAPgetStationNum())
		balloone.brake(), balloone.blink();
	else
		server.handleClient();
}

