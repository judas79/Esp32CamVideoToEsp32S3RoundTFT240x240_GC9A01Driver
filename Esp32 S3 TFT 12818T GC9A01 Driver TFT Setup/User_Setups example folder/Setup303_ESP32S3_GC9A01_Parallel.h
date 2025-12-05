// Setup303_ESP32S3_GC9A01_Parallel.h

// If ID 303 is already being used, in the user_settings folder, rename to a higher number like: #define USER_SETUP_ID 403
#define USER_SETUP_ID 303
#define ESP32_PARALLEL

// ===== TFT PARALLEL DISPLAY PINS =====
// Data pins (D0-D7)
#define TFT_D0 10
#define TFT_D1 11
#define TFT_D2 12
#define TFT_D3 13
#define TFT_D4 14
#define TFT_D5 15
#define TFT_D6 16
#define TFT_D7 17

// Control pins
#define TFT_WR  3
#define TFT_DC  18  
#define TFT_CS  2
#define TFT_RST 21
#define TFT_RD  -1
#define TFT_BL  42

// Add this line to DISABLE touch
//#define TOUCH_CS -1  // Disable touch

// ===== TOUCH CONFIGURATION (CST816) =====
#define TOUCH_CS -1                    // Not used for CST816
#define TOUCH_IRQ 45                   // Interrupt pin via TCA6408 P0

// CST816 I2C pins (shared with other I2C devices)
#define SDA 8
#define SCL 9
#define TOUCH_RST 0                    // Reset pin - IMPORTANT: Don't use as button!
#define CST816_I2C_ADDR 0x15

// Touch calibration values (from our calibration process)
#define TOUCH_X_MIN 11
#define TOUCH_X_MAX 226  
#define TOUCH_Y_MIN 17
#define TOUCH_Y_MAX 226

// Touch debouncing
#define TOUCH_DEBOUNCE_MS 250

// ===== DISPLAY SETTINGS =====
#define GC9A01_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 240
#define TFT_INVERSION_ON
#define SPI_FREQUENCY 40000000

// Display orientation (0, 1, 2, 3)
#define TFT_ROTATION 0  // Use 0 since we handle rotation in touch transformation

// ===== TOUCH SETTINGS =====
// Uncomment if using TFT_eSPI's built-in touch support
// #define TOUCH_DRIVER 0x816   // CST816
// #define TOUCH_SDA 8
// #define TOUCH_SCL 9  
// #define TOUCH_IRQ 45

// ===== FONT SETTINGS =====
// You can dissable some of the fonts, to get better functionality; less taxing on processesor.
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT


// NO SPI port definitions needed for parallel!

// For SPI displays only:
//#define USE_HSPI_PORT    // Use HSPI SPI peripheral
// OR
//#define USE_FSPI_PORT    // Use FSPI SPI peripheral (ESP32-S3)