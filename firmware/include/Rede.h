#ifndef Rede_H
#define Rede_H

#include <WiFi.h>
#include <WebServer.h>
#include "Interface.h"
#include "Balloone.h"

WebServer server(80);

bool Rede_Init(Balloone& balloone){
	WiFi.mode(WIFI_AP);
	bool wifi_created = WiFi.softAP("Balloone - Grupo 4", "Balloone123");

	server.on("/", [](){
		server.send(200, "text/html", interface);
	});
	server.on("/F", [&](){
		balloone.forward();
	});
	server.on("/B", [&](){
		balloone.backward();
	});
	server.on("/R", [&](){
		balloone.clockwise();
	});
	server.on("/L", [&](){
		balloone.counter_clockwise();
	});
	server.begin();

	return wifi_created;
}

#endif
