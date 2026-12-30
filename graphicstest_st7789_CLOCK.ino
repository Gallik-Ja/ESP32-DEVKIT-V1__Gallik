/************************CLOCK**************************************************
  This is a library for several Adafruit displays based on ST77* drivers.
           FOR:   Arduino IDE Version: 2.3.10
                  ESP32 DEVKIT V1  +  2.8" SPI ST7789 320x240
            Sketch / Include Library/Adafruit ST7735 and ST7789 Library
 TFT    ESP32 DEVKIT V1
 CS  	  15
 RST  	4
 DC  	  2
 MOSI 	23    SDI
 SCK 	  18
 LED    +3,3
 MISO 	19   SDO// NO MUST - Nemusi byt
 --------------------------------------------------------------------------
  This project serves only as an example of working with a variable and a counter.
  microSD card is not required.
  These display use TFT to communicate, 5 pins are required to
  interface (RST is optional).

  Adafruit invests time and resources providing this open source code,
  please support Adafruit and open-source hardware by purchasing
  products from Adafruit!

  Written by Gallik J./Limor Fried/Ladyada for Adafruit Industries.
  MIT license, all text above must be included in any redistribution
 **************************************************************************/

#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <SPI.h>

#if defined(ARDUINO_FEATHER_ESP32) // Feather Huzzah32
  #define TFT_CS         14
  #define TFT_RST        15
  #define TFT_DC         32

#elif defined(ESP8266)
  #define TFT_CS         4
  #define TFT_RST        16
  #define TFT_DC         5

#else
  // ESP32 DEVKIT V1
  // These pins will also work for the 2.8" TFT shield. ST7789 320x240
  #define TFT_CS        15
  #define TFT_RST        4 // Or set to -1 and connect to Arduino RESET pin
  #define TFT_DC         2
#endif

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
//Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);
  // Color definitions
#define  BLACK       0x0000      //*   0,   0,   0 */ Cierna
#define  BLUE        0x001F      //*   0,   0, 255 */ Modra
#define  GREEN       0x07E0      //*   0, 255,   0 */ Zelena
#define  CYAN        0x07FF      //*   0, 255, 255 */ Azurova
#define  RED         0xF800      //* 255,   0,   0 */ Cervena
#define  MAGENTA     0xF81F      //* 255,   0, 255 */ Purova
#define  YELLOW      0xFFE0      //* 255, 255,   0 */ Zlta
#define  WHITE       0xFFFF      //* 255, 255, 255 */ Biela
#define  ORANGE      0xFD20      //* 255, 165,   0 */ Oranzova
#define  GREENYELLOW 0xAFE5      //* 173, 255,  47 */ Zelenozlta

uint8_t sekundy = 0;
uint8_t minuty  = 0;
uint8_t hod  = 0;
unsigned long poslednyTik = 0;
const unsigned long interval = 1000; // 1 sekunda

float p = 3.1415926;

void setup(void) {
  Serial.begin(9600);
  // OR use this initializer (uncomment) if using a 2.8" 320x240 TFT:
  tft.init(240, 320);           // Init ST7789 320x240
  Serial.println(F("Initialized"));

  uint16_t time = millis();
  tft.fillScreen(ST77XX_WHITE);
  time = millis() - time;
  Serial.println(time, DEC);
  delay(50);
}

void loop() {
// DISPLAY
  tft.invertDisplay(false);
  tft.fillRect(28, 92, 160, 42, YELLOW); // x, y, šírka, výška, farba pozadia

  tft.setTextColor(ST77XX_RED); // funguje v Adafruit GFX / TFT_eSPI
  tft.setCursor(40, 100);
  tft.setTextSize(3);

  if (hod < 10) tft.print('0');
  tft.print(hod);
  tft.print(':');
  if (minuty < 10) tft.print('0');
  tft.print(minuty);
  tft.print(':');
  if (sekundy < 10) tft.print('0');
  tft.println(sekundy);

 unsigned long aktualnyCas = millis();

 if (aktualnyCas - poslednyTik >= interval) {
  poslednyTik += interval; // menší kumulatívny posun než = aktualnyCas

  sekundy++;
  if (sekundy >= 60) {
    sekundy = 0;
    minuty++;
   if (minuty >= 60) {
     minuty = 0;
     hod++;
      if (hod >= 24) {
        hod = 0; // pre stopky cez 24 h tento blok vymaž
      }
    }
  }
}

  tft.setCursor(70, 20);
  tft.setTextColor(BLACK); // 0x0000  /*   0,   0,   0 */ Cierna
  tft.setTextSize(3);
  tft.println("CLOCK"); //

 tft.setCursor(0, 50);
 tft.setTextSize(2);
 tft.println("Experimental Project");
  delay(930);
}

