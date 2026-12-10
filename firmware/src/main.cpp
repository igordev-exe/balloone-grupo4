#include <Arduino.h>
#include "Balloone.h"
#include "Rede_Control.h"
#include "Rede_Camera.h"

Balloone balloone(12,13,32,33,15);

void setup(){
	Serial.begin(115200);

	WiFi.mode(WIFI_AP);
	WiFi.softAP("Balloone - Grupo 4", "Balloone123");

  Server_Control_Init(balloone);
	Server_Camera_Init();
}

void loop(){
	if(not WiFi.softAPgetStationNum()){
		balloone.brake();
		balloone.led_blink();
	}
	else{
		balloone.led_on();
		control_server.handleClient();
	}
}

