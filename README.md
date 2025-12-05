# Esp32CamVideoToEsp32S3RoundTFT240x240\_GC9A01Driver



Send video from Esp32Cam to Esp32S3TFT using websocket WiFi



Background:



This project is based on, and is an extension of a project created by MateKingGamer on GitHub.
The hardware he used was an Esp32-Cam and a Esp32 Wroom, with a 1.8" TFT 128x160 Full View Display,
using the ST7735 driver, inside of the TFT_eSPI library.
You can locate that projects files and codes at:
https://github.com/MateKingGamer/ESP-32-CAM-to-ESP-32-TFT-DISPLAY/tree/main


Tutorial:


https://www.youtube.com/watch?v=WB02i\_E\_joc\&t=9s



Main objectives, and results, so far:



This project has the same objectives, but involves some different hardware and software.
The Esp32 Cam remains the same, but this project uses the generic Esp32 S3 Tft 12818T module sold on AliExpress.

I purchased mine from the Jessinie Store (AliExpress).


The module was sold as having flash = 16, and psram = 8, but after testing discovered it was psram = 16.
The Round TFT is attached to the Esp32 S3, and the SPI pinout attachments are unavailable on the sellers site,
and are different from the pins I saw posted for other 249x240 TFTs.


This project includes SPI pins, that can be used for that, but better yet, use of the parallel interface.
It has example settings for use with the GC9A01 driver, within the TFT\_eSPI library.
Also included are the board settings for the Esp32 S3 TFT module, as well as the settings, and examples for the touch screen built-in to the TFT.
The Data sheet from the Esp32 S3 TFT is also included.


I did this with the help of Gemini AI and even more help from Deep Seek and was testing, instead organizing, the files.
I'm still not finished, but thought I should start sorting data now, before I add more fuel to the fire.  We will be concentrating our efforts
on updating the esp32-Cam software, to an updated Espressif platform, so we can calibrate the orientation settings before sending them
to the server via wifi.



Project Overview, by the Deep Seek AI



This project provides full support for the ESP32-S3 round TFT display with parallel
interface and capacitive touch input. Includes custom calibration, touch debouncing,
and circle boundary detection for the circular display.

% Hardware Specifications

MCU: ESP32-S3
Display: 1.28" round GC9A01 IPS TFT
Resolution: 240x240 pixels
Interface: 8-bit parallel 180
Touch: CST816 capacitive touch controller
Touch Interface: I2C



# ESP32-S3 Round TFT with Touch Interface

240x240 round GC9A@1 parallel TFT with CST816 touch controller for ESP32-S3.



## Features



* Parallel 8-bit TFT interface
* Capacitive touch with custom calibration
* 270° orientation with custom transformation
* Circle boundary detection



## Pinout

* TFT Parallel: De-D7 (GPIO 10-17)
* Touch I2C: SDA=8, SCL=9, RST=0



## Calibration

Touch area mapped from X:11-226, Y:17-226 to 240x240 display

#### 

#### Disclaimer:



Use at your own discretion, this Repo was created quickly, to help people that by these generic modules.

If you think your module might break or fail, don't use this software.  As I said previously, 

code was created in the last days of Nov. 2025, and has not been test thoroughly, and I can almost guaranteed, 

to have errors.

