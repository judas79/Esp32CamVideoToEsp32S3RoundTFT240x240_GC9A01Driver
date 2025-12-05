#include <Wire.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

// Touch configuration
#define TOUCH_I2C_ADDR 0x15
#define SDA_PIN 8
#define SCL_PIN 9
#define TOUCH_RST 0
#define TOUCH_IRQ 45

void setup() {
  Serial.begin(115200);
  
  // Initialize display
  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);
  
  // Initialize I2C for touch
  Wire.begin(SDA_PIN, SCL_PIN);
  
  // Initialize touch reset pin
  pinMode(TOUCH_RST, OUTPUT);
  digitalWrite(TOUCH_RST, HIGH); // Release reset
  
  // Turn on backlight
  pinMode(42, OUTPUT);
  digitalWrite(42, HIGH);
  
  // Reset touch controller
  resetTouch();
  
  tft.setTextColor(TFT_WHITE);
  tft.drawString("Touch Test - Parallel", 50, 100, 2);
  tft.drawString("Check Serial Monitor", 50, 120, 2);
  
  Serial.println("Touch test started...");
  Serial.println("Touch the screen and check for coordinates in Serial Monitor");
}

void loop() {
  readTouch();
  delay(100);
}

void resetTouch() {
  digitalWrite(TOUCH_RST, LOW);
  delay(10);
  digitalWrite(TOUCH_RST, HIGH);
  delay(50);
  Serial.println("Touch controller reset");
}

void readTouch() {
  // Check if touch controller is present
  Wire.beginTransmission(TOUCH_I2C_ADDR);
  if (Wire.endTransmission() != 0) {
    return; // Touch controller not responding
  }
  
  // Read touch data registers
  Wire.beginTransmission(TOUCH_I2C_ADDR);
  Wire.write(0x01); // Touch status register
  Wire.endTransmission(false);
  
  Wire.requestFrom(TOUCH_I2C_ADDR, 6); // Read 6 bytes of touch data
  
  if (Wire.available() == 6) {
    uint8_t touchStatus = Wire.read();
    uint8_t touchXHigh = Wire.read();
    uint8_t touchXLow = Wire.read();
    uint8_t touchYHigh = Wire.read();
    uint8_t touchYLow = Wire.read();
    uint8_t touchData = Wire.read();
    
    // Check if touch is detected
    if (touchStatus & 0x01) {
      // Combine coordinates (adjust based on CST816 datasheet)
      uint16_t touchX = (touchXHigh << 8) | touchXLow;
      uint16_t touchY = (touchYHigh << 8) | touchYLow;
      
      // Convert coordinates if needed (depends on screen rotation)
      touchX = 240 - touchX; // May need adjustment
      touchY = 240 - touchY; // May need adjustment
      
      Serial.printf("Touch detected - X: %d, Y: %d\n", touchX, touchY);
      
      // Visual feedback on screen
      tft.fillCircle(touchX, touchY, 5, TFT_RED);
    }
  }
}