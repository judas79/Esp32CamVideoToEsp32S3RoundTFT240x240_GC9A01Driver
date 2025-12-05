/*
This code, created by MateKingGamer, has been modified by, Rodman Underhill, to work with the 240x240 round TFT,
that is attached to the Esp32 S3 TFT.  This Code works with espressif platform 1.0.4 found in the boards download 
section of the Arduino IDE.  It works on my Esp32 cam, but I have not tested it with other camera based micro-controllers.
TODO  Needs to be updated to a new versions of espressif platform as to be able to use the 240x240 framesize setting.
*/
#include "esp_camera.h"
#include <WiFi.h>
#include <ArduinoWebsockets.h>
/*
// not supported esp32 board 1.0.4
//#ifndef FRAMESIZE_240X240
//#define FRAMESIZE_240X240 (13) // The numerical index for 240x240 resolution (often '13' in newer libs, verify if possible)
//#endif
*/

//
// WARNING!!! Make sure that you have either selected ESP32 Wrover Module,
//            or another board which has PSRAM enabled
//

// Select camera model
//#define CAMERA_MODEL_WROVER_KIT
//#define CAMERA_MODEL_ESP_EYE
//#define CAMERA_MODEL_M5STACK_PSRAM
//#define CAMERA_MODEL_M5STACK_WIDE
#define CAMERA_MODEL_AI_THINKER

#include "camera_pins.h"

const char* ssid = "esp32net";
const char* password = "123456789";

const char* websockets_server_host = "192.168.4.1";
const uint16_t websockets_server_port = 80;

using namespace websockets;
WebsocketsClient client;

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 10000000;
  config.pixel_format = PIXFORMAT_JPEG;
  //init with high specs to pre-allocate larger buffers
  if(psramFound()){
    //config.frame_size = FRAMESIZE_QCIF; // 320x240
    //config.frame_size = FRAMESIZE_240X240; // 240x240 // not supported esp32 board 1.0.4 platform
    //config.frame_size = (framesize_t)FRAMESIZE_240X240; // not supported esp32 board 1.0.4 platform
    config.frame_size = FRAMESIZE_QVGA; // (320 x 240) Use a standard, supported resolution
    config.jpeg_quality = 10;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }


  // camera init
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;

    
  // In ESP32-CAM setup, after camera init: flip the screen, and mirror horizontaly NOT WORKING WITH ESPRESSIF V 1.0.4
  sensor_t *s = esp_camera_sensor_get();
  s->set_hmirror(s, 0);  // Horizontal mirror ON
  s->set_vflip(s, 0);    // Vertical flip OFF
  }


  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");

  Serial.print("Camera Ready! Use 'http://");
  Serial.print(WiFi.localIP());
  Serial.println("' to connect");

  while(!client.connect("ws://192.168.4.1:80")){
    delay(500);
    Serial.print(".");
  }

  Serial.println("Socket Connected!");  
}

void loop() {
  camera_fb_t *fb = NULL;
  esp_err_t res = ESP_OK;
  fb = esp_camera_fb_get();
  if(!fb){
    Serial.println("Camera capture failed");
    esp_camera_fb_return(fb);
    return;
  }

  size_t fb_len = 0;
  if(fb->format != PIXFORMAT_JPEG){
    Serial.println("Non-JPEG data not implemented");
    return;
  }

  client.sendBinary((const char*) fb->buf, fb->len);
  esp_camera_fb_return(fb);
}
