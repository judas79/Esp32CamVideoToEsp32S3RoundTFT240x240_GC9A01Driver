Important!

This is how to set up these files with the TFT_eSPI library.  Works on the 2025 version, and older versions, also.
This example code uses Parallel connection, which is faster than SPI, but the SPI information and pins are in the docs.
Also we found the GFX library worked well with the 'Touch' features.

1. Install the TFT_eSPI library, in your Programmer environment (Ardiono IDE).

2. Find where the files where installed.  Usually C://<user name>/Documents/Arduino/libraries/TFT_eSPI

3. In the TFT_eSPI folder look for the 'User_Setup_Select.h' file and open it with notepad, or notepad++...etc.

4. Make a copy name it original User_Setup_Select.h, so you can use it, to return to your original configuration.

5. Modify it, to reflect the changes in file in the 'User_Setup_Select example'  folder:  
   comment out: #include <User_Setup.h>, then include:  #include <User_Setups/Setup303_ESP32S3_GC9A01_Parallel.h> 


//#include <User_Setup.h>           // Default setup is root library folder

//******************************** TESTING A USER_SETUP FILE FOR ESP32 S3 TFT WORKING! **************************************
#include <User_Setups/Setup303_ESP32S3_GC9A01_Parallel.h>  // Custom setup for ESP32-S3 GC9A01


6. Leave everything else alone.

7. Open your User_Setups folder;  if there is not a file with 303 written on it, copy paste the file within the 'User_Setups example folder'
   and paste it into your 'User_Setups' folder, and close it.

8. Open the example code in the Arduino Ide.

9.  Make sure you board setup is set up, like the board configuration settings, for esp32 S3 TFT, that is posted in this repo.

10. Check for other library dependencies with a 'Verify' run.  If all is good upload.  Don't forget to push the middle button,
    on the esp32 S3 TFT, when it gets to connecting... in the output window.

11. unplug and re-insert and turn on by pressing center button for around 4 seconds.  Click on serial monitor, in Arduino ide.

12. The IP for your server on the Esp32 S3 TFT, should display in serial monitor.

13. Copy and paste that IP into the sketch, for the esp32-cam and save.

14. In your boards search, within the Arduino IDE downgrade the Espressive board version, all the way down to 1.0.4.

15. After that installs, change your board settings to the AI thinker-cam and upload the esp32 cam software to your esp32 cam.
    
Restart both modules, don't forget to press the middle button on the esp32 S3 TFT, to turn it on.  Video should start with a few seconds...

I apologize in advance, that the Repo is disorganized, but I didn't know it anything would work, and that I would have to make all these alteration,
to work with the 240x240, and tried to unscramble all of this, after a week of scattering these files, all over my computers, then downloading
the GitHub app, to upload it.