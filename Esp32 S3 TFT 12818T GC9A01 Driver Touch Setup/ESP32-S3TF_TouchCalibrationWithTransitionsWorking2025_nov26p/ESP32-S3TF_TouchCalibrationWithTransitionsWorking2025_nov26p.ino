#include <Wire.h>

#define TOUCH_I2C_ADDR 0x15
#define SDA_PIN 8
#define SCL_PIN 9
#define TOUCH_RST 0

// Debouncing
unsigned long lastTouchTime = 0;
const unsigned long TOUCH_DELAY = 250;

// Your calibration values
const int16_t TOUCH_X_MIN = 11;
const int16_t TOUCH_X_MAX = 226;
const int16_t TOUCH_Y_MIN = 17;
const int16_t TOUCH_Y_MAX = 226;

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("=== FINAL Working Touch ===");
  Serial.println("Custom transformation: 180° X-flip + normal Y");
  Serial.println();
  
  Wire.begin(SDA_PIN, SCL_PIN);
  pinMode(TOUCH_RST, OUTPUT);
  resetTouch();
}

void loop() {
  uint16_t rawX, rawY;
  
  if (readCorrectTouchData(&rawX, &rawY)) {
    if (millis() - lastTouchTime > TOUCH_DELAY) {
      lastTouchTime = millis();
      
      processTouch(rawX, rawY);
    }
  }
  
  delay(50);
}

void processTouch(uint16_t rawX, uint16_t rawY) {
  // Map from touch area to display area
  uint16_t displayX = map(rawX, TOUCH_X_MIN, TOUCH_X_MAX, 0, 239);
  uint16_t displayY = map(rawY, TOUCH_Y_MIN, TOUCH_Y_MAX, 0, 239);
  
  // FINAL WORKING TRANSFORMATION:
  uint16_t finalX = 239 - displayX;  // Flip X-axis (180°)
  uint16_t finalY = displayY;        // Keep Y-axis normal
  
  // Determine position
  String area = "";
  if (finalX < 80) area = "LEFT ";
  else if (finalX > 160) area = "RIGHT ";
  
  if (finalY < 80) area += "TOP";
  else if (finalY > 160) area += "BOTTOM";
  
  if (area == "") area = "CENTER";
  
  // Circle boundary check (optional)
  int centerX = 120, centerY = 120;
  float distance = sqrt(pow(finalX - centerX, 2) + pow(finalY - centerY, 2));
  bool insideCircle = distance <= 120;
  
  Serial.printf("Touch: X=%3d, Y=%3d -> %s", finalX, finalY, area.c_str());
  if (!insideCircle) Serial.print(" [OUTSIDE CIRCLE]");
  Serial.println();
}

bool readCorrectTouchData(uint16_t *x, uint16_t *y) {
  Wire.beginTransmission(TOUCH_I2C_ADDR);
  Wire.write(0x03);
  if (Wire.endTransmission(false) != 0) return false;
  
  Wire.requestFrom(TOUCH_I2C_ADDR, 4);
  if (Wire.available() == 4) {
    uint8_t xHigh = Wire.read();
    uint8_t xLow = Wire.read();
    uint8_t yHigh = Wire.read();
    uint8_t yLow = Wire.read();
    
    *x = ((xHigh & 0x0F) << 8) | xLow;
    *y = ((yHigh & 0x0F) << 8) | yLow;
    return true;
  }
  return false;
}

void resetTouch() {
  digitalWrite(TOUCH_RST, LOW);
  delay(10);
  digitalWrite(TOUCH_RST, HIGH);
  delay(50);
}