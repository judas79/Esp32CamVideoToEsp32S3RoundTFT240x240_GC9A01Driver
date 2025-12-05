#include <SPI.h>
#include <ArduinoWebsockets.h>
#include <WiFi.h>
#include <TJpg_Decoder.h>

#define BLACK 0x0000
#define WHITE 0xFFFF

#include <Arduino_GFX_Library.h>

// Parallel display bus setup
Arduino_DataBus *bus = new Arduino_ESP32LCD8(
  18 /* DC */, 2 /* CS */, 3 /* WR */, -1 /* RD */,
  10 /* D0 */, 11 /* D1 */, 12 /* D2 */, 13 /* D3 */,
  14 /* D4 */, 15 /* D5 */, 16 /* D6 */, 17 /* D7 */
);

// Display - NO ROTATION here, we'll use setRotation()
Arduino_GFX *gfx = new Arduino_GC9A01(bus, 21 /* RST */, 0 /* rotation */, true /* IPS */);

const char* ssid = "esp32net";
const char* password = "123456789";

using namespace websockets;
WebsocketsServer server;
WebsocketsClient client;

// ULTRA SIMPLE render - fastest possible
bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap)
{
  // Direct draw - NO processing
  if (y >= 240) return 0;
  gfx->draw16bitRGBBitmap(x, y, bitmap, w, h);
  return 1;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Initialize display
  gfx->begin();
  
  // CRITICAL: Try DIFFERENT rotations here
  // Options: 0, 1, 2, or 3
  // Since text was upside down with rotation 2, try 0 or 1
  gfx->setRotation(0);  // TRY THIS FIRST
  
  gfx->fillScreen(BLACK);
  
  // Backlight
  pinMode(42, OUTPUT);
  digitalWrite(42, HIGH);

  // Quick test
  gfx->setTextColor(WHITE, BLACK);
  gfx->setTextSize(3);
  gfx->setCursor(80, 100);
  gfx->print("UP");  // This should read "UP" not "dn"
  
  Serial.println("\n=== TEST ===");
  Serial.println("If 'UP' is readable (not upside down), rotation is correct");
  Serial.println("If 'UP' is upside down, change setRotation() value");
  Serial.println("Options: 0, 1, 2, or 3");
  
  delay(2000);
  gfx->fillScreen(BLACK);

  // JPEG decoder - FASTEST
  TJpgDec.setJpgScale(1);
  TJpgDec.setCallback(tft_output);

  // WiFi
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("\nAP IP: ");
  Serial.println(IP);

  server.listen(80);
  
  Serial.println("\n=== READY ===");
  Serial.println("Using: Direct draw (max FPS)");
  Serial.println("Orientation must be fixed in ESP32-CAM code");
}

void loop() {
  static bool clientConnected = false;
  
  if(server.poll()){
    client = server.accept();
    clientConnected = true;
    Serial.println("\n*** CLIENT CONNECTED ***");
    
    // Quick connection indicator
    gfx->fillScreen(BLACK);
    gfx->setCursor(80, 110);
    gfx->print("LIVE");
    delay(300);
    gfx->fillScreen(BLACK);
  }

  if(clientConnected && client.available()){
    client.poll();
    WebsocketsMessage msg = client.readBlocking();
    
    // FAST: Direct display
    TJpgDec.drawJpg(0, 0, (const uint8_t*)msg.c_str(), msg.length());
  }
}