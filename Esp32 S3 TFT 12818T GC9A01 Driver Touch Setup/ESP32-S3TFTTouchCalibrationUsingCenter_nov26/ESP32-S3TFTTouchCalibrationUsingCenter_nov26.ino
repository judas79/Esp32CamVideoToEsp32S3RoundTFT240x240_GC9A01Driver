#include <Wire.h>

#define TOUCH_I2C_ADDR 0x15
#define SDA_PIN 8
#define SCL_PIN 9
#define TOUCH_RST 0

// Calibration structure
struct TouchCalibration {
  int16_t x_min = 4095;
  int16_t x_max = 0;
  int16_t y_min = 4095;
  int16_t y_max = 0;
  int16_t x_offset = 0;
  int16_t y_offset = 0;
  float x_scale = 1.0;
  float y_scale = 1.0;
};

TouchCalibration calib;
bool calibrating = true;
int calibrationStep = 0;

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("=== Touch Screen Calibration ===");
  Serial.println("For 270° rotation on 240x240 round display");
  Serial.println();
  
  Wire.begin(SDA_PIN, SCL_PIN);
  pinMode(TOUCH_RST, OUTPUT);
  resetTouch();
  
  startCalibration();
}

void loop() {
  if (calibrating) {
    runCalibration();
  } else {
    // Test calibrated touch
    testCalibratedTouch();
  }
}

void startCalibration() {
  Serial.println("CALIBRATION MODE");
  Serial.println("1. Touch the CENTER of the screen");
  Serial.println("   (aim for the exact middle)");
  Serial.println("2. Touch all four edges repeatedly");
  Serial.println("3. Touch center again to finish");
  Serial.println();
  Serial.println("Ready for step 1: Touch CENTER");
  Serial.println("----------------------------------------");
}

void runCalibration() {
  uint16_t rawX, rawY;
  
  if (readRawTouchData(&rawX, &rawY)) {
    switch (calibrationStep) {
      case 0: // First center touch
        Serial.printf("Center point recorded: X=%d, Y=%d\n", rawX, rawY);
        calib.x_offset = 2048 - rawX; // Target center is ~2048 (4096/2)
        calib.y_offset = 2048 - rawY;
        calibrationStep = 1;
        Serial.println();
        Serial.println("Step 2: Now touch all edges (corners) repeatedly");
        Serial.println("Try to reach the very edges of the touch area");
        Serial.println("----------------------------------------");
        break;
        
      case 1: // Edge collection
        // Update min/max values
        if (rawX < calib.x_min) calib.x_min = rawX;
        if (rawX > calib.x_max) calib.x_max = rawX;
        if (rawY < calib.y_min) calib.y_min = rawY;
        if (rawY > calib.y_max) calib.y_max = rawY;
        
        Serial.printf("Edges: X[%4d-%4d] Y[%4d-%4d] Current: X=%4d, Y=%4d\n", 
                     calib.x_min, calib.x_max, calib.y_min, calib.y_max, rawX, rawY);
        
        // Check if we have reasonable range
        if ((calib.x_max - calib.x_min) > 1000 && (calib.y_max - calib.y_min) > 1000) {
          calibrationStep = 2;
          Serial.println();
          Serial.println("Good range detected! Touch center to finish calibration.");
          Serial.println("----------------------------------------");
        }
        break;
        
      case 2: // Final center touch to finish
        calculateCalibration();
        calibrating = false;
        Serial.println();
        Serial.println("=== CALIBRATION COMPLETE ===");
        printCalibrationData();
        Serial.println();
        Serial.println("Now testing calibrated touch...");
        Serial.println("Touch anywhere to test coordinates");
        Serial.println("----------------------------------------");
        break;
    }
    
    delay(200); // Prevent too many rapid readings
  }
}

void testCalibratedTouch() {
  uint16_t rawX, rawY;
  
  if (readRawTouchData(&rawX, &rawY)) {
    // Apply calibration
    int16_t calibratedX = applyCalibrationX(rawX);
    int16_t calibratedY = applyCalibrationY(rawY);
    
    // Apply 270° rotation
    uint16_t finalX, finalY;
    finalX = calibratedY;                    // X becomes Y
    finalY = 239 - calibratedX;              // Y becomes inverted X
    
    // Clamp to screen bounds
    finalX = constrain(finalX, 0, 239);
    finalY = constrain(finalY, 0, 239);
    
    // Calculate distance from center (for round display)
    int centerX = 120, centerY = 120;
    float distance = sqrt(pow(finalX - centerX, 2) + pow(finalY - centerY, 2));
    
    Serial.printf("Raw: X=%4d, Y=%4d -> Calib: X=%3d, Y=%3d -> Final: X=%3d, Y=%3d", 
                 rawX, rawY, calibratedX, calibratedY, finalX, finalY);
    
    if (distance > 120) {
      Serial.print(" [OUTSIDE CIRCLE]");
    } else {
      Serial.print(" [INSIDE CIRCLE]");
    }
    Serial.println();
    
    delay(100);
  }
}

void calculateCalibration() {
  // Calculate scaling factors
  calib.x_scale = 239.0 / (calib.x_max - calib.x_min);
  calib.y_scale = 239.0 / (calib.y_max - calib.y_min);
  
  Serial.println("Calibration calculated:");
  Serial.printf("X range: %d to %d (span: %d)\n", calib.x_min, calib.x_max, calib.x_max - calib.x_min);
  Serial.printf("Y range: %d to %d (span: %d)\n", calib.y_min, calib.y_max, calib.y_max - calib.y_min);
  Serial.printf("X offset: %d, Y offset: %d\n", calib.x_offset, calib.y_offset);
  Serial.printf("X scale: %.6f, Y scale: %.6f\n", calib.x_scale, calib.y_scale);
}

int16_t applyCalibrationX(uint16_t raw) {
  int16_t calibrated = (raw + calib.x_offset - calib.x_min) * calib.x_scale;
  return constrain(calibrated, 0, 239);
}

int16_t applyCalibrationY(uint16_t raw) {
  int16_t calibrated = (raw + calib.y_offset - calib.y_min) * calib.y_scale;
  return constrain(calibrated, 0, 239);
}

bool readRawTouchData(uint16_t *x, uint16_t *y) {
  Wire.beginTransmission(TOUCH_I2C_ADDR);
  Wire.write(0x02);
  Wire.endTransmission(false);
  
  Wire.requestFrom(TOUCH_I2C_ADDR, 7);
  
  if (Wire.available() == 7) {
    uint8_t touchPoints = Wire.read();
    uint8_t event = Wire.read();
    uint8_t xHigh = Wire.read();
    uint8_t xLow = Wire.read();
    uint8_t yHigh = Wire.read();
    uint8_t yLow = Wire.read();
    uint8_t gesture = Wire.read();
    
    if (touchPoints > 0) {
      *x = ((xHigh & 0x0F) << 8) | xLow;
      *y = ((yHigh & 0x0F) << 8) | yLow;
      return true;
    }
  }
  return false;
}

void resetTouch() {
  digitalWrite(TOUCH_RST, LOW);
  delay(10);
  digitalWrite(TOUCH_RST, HIGH);
  delay(50);
}

void printCalibrationData() {
  Serial.println("=== CALIBRATION DATA FOR YOUR SKETCH ===");
  Serial.println("Copy these values into your main project:");
  Serial.println();
  Serial.printf("const int16_t X_MIN = %d;\n", calib.x_min);
  Serial.printf("const int16_t X_MAX = %d;\n", calib.x_max);
  Serial.printf("const int16_t Y_MIN = %d;\n", calib.y_min);
  Serial.printf("const int16_t Y_MAX = %d;\n", calib.y_max);
  Serial.printf("const int16_t X_OFFSET = %d;\n", calib.x_offset);
  Serial.printf("const int16_t Y_OFFSET = %d;\n", calib.y_offset);
  Serial.printf("const float X_SCALE = %.6f;\n", calib.x_scale);
  Serial.printf("const float Y_SCALE = %.6f;\n", calib.y_scale);
  Serial.println();
}