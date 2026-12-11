#ifndef Camera_H
#define Camera_H

#include "esp_camera.h"

String header_options =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Cache-Control: no-cache\r\n"
        "Connection: close\r\n"
        "\r\n";

esp_err_t Camera_Init(){
	camera_config_t config;

	config.ledc_channel = LEDC_CHANNEL_0;
	config.ledc_timer = LEDC_TIMER_0;

	config.pin_d0 = 4;
	config.pin_d1 = 5;
	config.pin_d2 = 18;
	config.pin_d3 = 19;
	config.pin_d4 = 36;
	config.pin_d5 = 39;
	config.pin_d6 = 34;
	config.pin_d7 = 35;

	config.pin_xclk = 21;
	config.pin_pclk = 22;
	config.pin_vsync = 25;
	config.pin_href = 23;
	config.pin_sccb_sda = 26;
	config.pin_sccb_scl = 27;

	config.pin_pwdn = -1;
	config.pin_reset = -1;

	config.xclk_freq_hz = 20000000;
	config.pixel_format = PIXFORMAT_JPEG;

	config.frame_size = FRAMESIZE_QVGA;
	config.jpeg_quality = 12;
	config.fb_count = 2;

	config.grab_mode = CAMERA_GRAB_LATEST;
	config.fb_location = CAMERA_FB_IN_PSRAM;

	return esp_camera_init(&config);
}

#endif
