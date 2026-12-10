#ifndef Rede_Control_H
#define Rede_Control_H

#include <WebServer.h>
#include "Interface.h"
#include "Balloone.h"

WebServer control_server(80);

void Server_Control_Init(Balloone& balloone){
	control_server.on("/", [](){
		control_server.send(200, "text/html", interface);
	});
	control_server.on("/F", [&](){
		balloone.forward();
	});
	control_server.on("/B", [&](){
		balloone.backward();
	});
	control_server.on("/R", [&](){
		balloone.rotate_clockwise();
	});
	control_server.on("/L", [&](){
		balloone.rotate_counter_clockwise();
	});
	control_server.on("/restart", [&](){
		ESP.restart();
	});
	control_server.begin();
}

#endif
