#ifndef Rede_Camera_H
#define Rede_Camera_H

#include "Camera.h"
WebServer camera_server(81);

void stream();

void camera_task(void *parameter){
	Serial.println(Camera_Init() == ESP_OK ? "Camera Initialized":"Camera Initializiation Failed");
	while(true)
		camera_server.handleClient(), vTaskDelay(pdMS_TO_TICKS(1));
}

void Server_Camera_Init(){
	camera_server.on("/stream", HTTP_GET, stream);
	camera_server.begin();
	xTaskCreate(camera_task,"CameraServer", 8192, NULL, 1, NULL);
}

void stream(){
    WiFiClient client = camera_server.client();
    client.print(header_options);
    Serial.println("Stream Started");
    while (client.connected()) {
        camera_fb_t *fb = esp_camera_fb_get();
        if (!fb) break;

        client.printf(
					"--frame\r\n"
					"Content-Type: image/jpeg\r\n"
					"Content-Length: %u\r\n\r\n", fb->len
				);
        client.write(fb->buf, fb->len);
        client.print("\r\n");

        esp_camera_fb_return(fb);
    }
    client.stop();
    Serial.println("Stream Ended");
}

#endif
