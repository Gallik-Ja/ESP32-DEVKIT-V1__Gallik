/**************************************************************************
  This is a library for several Adafruit displays based on ST77* drivers.
           FOR:   Arduino IDE Version: 2.3.10
                  ESP32 DEVKIT V1  -  2.8" SPI ST7789 320x240
            Sketch / Include Library/Adafruit ST7735 and ST7789 Library
 TFT    ESP32 DEVKIT V1
 CS  	  15
 RST  	4
 DC  	  2
 MOSI 	23    SDI
 SCK 	  18
 LED    +3,3
 MISO 	19   SDO// NO
 --------------------------------------------------------------------------
  
  The 2.0" TFT breakout
    ----> https://www.adafruit.com/product/4311


This project serves only as an example.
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

// OPTION 1 (recommended) is to use the HARDWARE SPI pins, which are unique
// to each board and not reassignable. For Arduino Uno: MOSI = pin 11 and
// SCLK = pin 13. This is the fastest mode of operation and is required if
// using the breakout board's microSD card.

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// OPTION 2 lets you interface the display using ANY TWO or THREE PINS,
// tradeoff being that performance is not as fast as hardware SPI above.
//#define TFT_MOSI 11  // Data out
//#define TFT_SCLK 13  // Clock out

//Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);
  // Color definitions
#define  BLACK       0x0000      //*   0,   0,   0 */ Cierna
#define  NAVY        0x000F      //*   0,   0, 128 */ Cierna Namornicka 
#define  DARKGREEN   0x03E0      //*   0, 128,   0 */ Tmavozelena
#define  DARKCYAN    0x03EF      //*   0, 128, 128 */ Cierno Tmavozirova
#define  MAROON      0x7800      //* 128,   0,   0 */ Cierno Gastanova
#define  PURPLE      0x780F      //* 128,   0, 128 */ Fialova
#define  PINK        0xF81F      // Fialova
#define  OLIVE       0x7BE0      //* 128, 128,   0 */ Olivova
#define  LIGHTGREY   0xC618      //* 192, 192, 192 */ Svetlosiva
#define  DARKGREY    0x7BEF      //* 128, 128, 128 */ Tmavosiva
#define  BLUE        0x001F      //*   0,   0, 255 */ Modra
#define  GREEN       0x07E0      //*   0, 255,   0 */ Zelena
#define  CYAN        0x07FF      //*   0, 255, 255 */ Azurova
#define  RED         0xF800      //* 255,   0,   0 */ Cervena
#define  MAGENTA     0xF81F      //* 255,   0, 255 */ Purova
#define  YELLOW      0xFFE0      //* 255, 255,   0 */ Zlta
#define  WHITE       0xFFFF      //* 255, 255, 255 */ Biela
#define  ORANGE      0xFD20      //* 255, 165,   0 */ Oranzova
#define  GREENYELLOW 0xAFE5      //* 173, 255,  47 */ Zelenozlta

float p = 3.1415926;

void setup(void) {
  Serial.begin(9600);
  //Serial.print(F("Hello! ST77xx TFT Test"));

    // OR use this initializer (uncomment) if using a 2.8" 320x240 TFT:
 tft.init(240, 320);           // Init ST7789 320x240
 //tft.invertDisplay(false);//////////////////////////////////////////////////
  // OR use this initializer (uncomment) if using a 1.9" 170x320 TFT:
  //tft.init(170, 320);           // Init ST7789 170x320

  // SPI speed defaults to SPI_DEFAULT_FREQ defined in the library, you can override it here
  // Note that speed allowable depends on chip and quality of wiring, if you go too fast, you
  // may end up with a black screen some times, or all the time.
  //tft.setSPISpeed(40000000);
  Serial.println(F("Initialized"));

  uint16_t time = millis();
  tft.fillScreen(ST77XX_BLACK);
  time = millis() - time;

  Serial.println(time, DEC);
  delay(50);
}
///////////////////////////////////////////
void loop() {
 tft.invertDisplay(true);
  tft.fillScreen(ST77XX_BLACK);
  // large block of text
  tft.setTextSize(1);
  testdrawtext("Lorem ipsum dolor sit amet, consectetur adipiscing elit. Curabitur adipiscing ante sed nibh tincidunt feugiat. Maecenas enim massa, fringilla sed malesuada et, malesuada sit amet turpis. Sed porttitor neque ut ante pretium vitae malesuada nunc bibendum. Nullam aliquet ultrices massa eu hendrerit. Ut sed nisi lorem. In vestibulum purus a tortor imperdiet posuere. ", ST77XX_WHITE);
  delay(3000);
//////////////////////////////////////////////////////////////////////////////////
// 1. Vyčistenie displeja
  tft.invertDisplay(false);
  tft.fillScreen(ST77XX_WHITE);
  // 2. – veľkosť 2, cierny text
  tft.setCursor(10, 20);
  tft.setTextColor(BLACK); // 0x0000  /*   0,   0,   0 */ Cierna
  tft.setTextSize(2);
  tft.println("Color BLACK 0000"); //
  delay(800);

  tft.setCursor(20, 40);
  tft.setTextColor(0x001F); // BLUE /0x001F/*0,   0, 255*/ Modra
  tft.setTextSize(2);
  tft.println("Color BLUE 001F");
  delay(700);

  tft.setCursor(30, 60); 
  tft.setTextColor(CYAN); //  0x07FF /*   0, 255, 255 */ Azurova
  tft.setTextSize(2);
  tft.println("Color CYAN 07FF");
  delay(600);

  tft.setCursor(10, 80);
  tft.setTextColor(MAGENTA); // 0xF81F /* 255,   0, 255 */ Purova modra
  tft.setTextSize(2);
  tft.println("Color MAGENTA F81F");
  delay(600);

  tft.setCursor(10, 100);
  tft.setTextColor(ORANGE); // 0xFD20 /* 255, 165,   0 */ Oranzova
  tft.setTextSize(2);
  tft.println("Color ORANGE FD20");
  delay(600);

  tft.setCursor(40, 120);
  tft.setTextColor(RED);  // 0xF800 /* 255,  0,  0 */ Cervena
  tft.setTextSize(2);
  tft.println("Color RED F800");

  tft.setCursor(30, 140);
  tft.setTextColor(GREEN); // 0x07E0/* 0, 255, 0 */ Zelena
  tft.setTextSize(2);
  tft.println("Color GREEN 07E0");
  delay(600);
  
  tft.setCursor(20, 160);
  tft.setTextColor(YELLOW); // 0xFFE0 /* 255, 255, 0 */ Zlta
  tft.setTextSize(2);
  tft.println("Color YELLOW FFE0"); //
  delay(500);
  /////////////////////////////////////////
  tft.setCursor(10, 180);
  tft.setTextColor(RED);  // 0xF800 /* 255,  0,  0 */ Cervena
  tft.setTextSize(3);
  tft.println("Color text 3");
  delay(6000);
  // a single pixel //////////////////////////////////////////////////////////////
  tft.invertDisplay(true);
  delay(1000);
  tft.drawPixel(tft.width()/2, tft.height()/2, ST77XX_GREEN);
  delay(500);

  // line draw test
  testlines(ST77XX_YELLOW);
  delay(500);
// optimized lines
  testfastlines(ST77XX_RED, ST77XX_BLUE);
  delay(500);

  testdrawrects(ST77XX_GREEN);
  delay(500);

  testfillrects(ST77XX_YELLOW, ST77XX_MAGENTA);
  delay(500);

  tft.fillScreen(ST77XX_BLACK);
  testfillcircles(10, ST77XX_BLUE);
  testdrawcircles(10, ST77XX_WHITE);
  delay(500);

  testroundrects();
  delay(500);

  testtriangles();
  delay(500);

  mediabuttons();
  delay(500);

  Serial.println("done");
  delay(10);

  tft.invertDisplay(true);
  delay(500);
  tft.invertDisplay(false);
  delay(1000);
}

void testlines(uint16_t color) {
  tft.fillScreen(ST77XX_BLACK);
  for (int16_t x=0; x < tft.width(); x+=6) {
    tft.drawLine(0, 0, x, tft.height()-1, color);
    delay(0);
  }
  for (int16_t y=0; y < tft.height(); y+=6) {
    tft.drawLine(0, 0, tft.width()-1, y, color);
    delay(0);
  }

  tft.fillScreen(ST77XX_BLACK);
  for (int16_t x=0; x < tft.width(); x+=6) {
    tft.drawLine(tft.width()-1, 0, x, tft.height()-1, color);
    delay(0);
  }
  for (int16_t y=0; y < tft.height(); y+=6) {
    tft.drawLine(tft.width()-1, 0, 0, y, color);
    delay(0);
  }

  tft.fillScreen(ST77XX_BLACK);
  for (int16_t x=0; x < tft.width(); x+=6) {
    tft.drawLine(0, tft.height()-1, x, 0, color);
    delay(0);
  }
  for (int16_t y=0; y < tft.height(); y+=6) {
    tft.drawLine(0, tft.height()-1, tft.width()-1, y, color);
    delay(0);
  }

  tft.fillScreen(ST77XX_BLACK);
  for (int16_t x=0; x < tft.width(); x+=6) {
    tft.drawLine(tft.width()-1, tft.height()-1, x, 0, color);
    delay(0);
  }
  for (int16_t y=0; y < tft.height(); y+=6) {
    tft.drawLine(tft.width()-1, tft.height()-1, 0, y, color);
    delay(0);
  }
}

void testdrawtext(char *text, uint16_t color) {
  tft.setCursor(0, 0);
  tft.setTextColor(color);
  tft.setTextWrap(true);
  tft.print(text);
}

void testfastlines(uint16_t color1, uint16_t color2) {
  tft.fillScreen(ST77XX_BLACK);
  for (int16_t y=0; y < tft.height(); y+=5) {
    tft.drawFastHLine(0, y, tft.width(), color1);
  }
  for (int16_t x=0; x < tft.width(); x+=5) {
    tft.drawFastVLine(x, 0, tft.height(), color2);
  }
}

void testdrawrects(uint16_t color) {
  tft.fillScreen(ST77XX_BLACK);
  for (int16_t x=0; x < tft.width(); x+=6) {
    tft.drawRect(tft.width()/2 -x/2, tft.height()/2 -x/2 , x, x, color);
  }
}

void testfillrects(uint16_t color1, uint16_t color2) {
  tft.fillScreen(ST77XX_BLACK);
  for (int16_t x=tft.width()-1; x > 6; x-=6) {
    tft.fillRect(tft.width()/2 -x/2, tft.height()/2 -x/2 , x, x, color1);
    tft.drawRect(tft.width()/2 -x/2, tft.height()/2 -x/2 , x, x, color2);
  }
}

void testfillcircles(uint8_t radius, uint16_t color) {
  for (int16_t x=radius; x < tft.width(); x+=radius*2) {
    for (int16_t y=radius; y < tft.height(); y+=radius*2) {
      tft.fillCircle(x, y, radius, color);
    }
  }
}

void testdrawcircles(uint8_t radius, uint16_t color) {
  for (int16_t x=0; x < tft.width()+radius; x+=radius*2) {
    for (int16_t y=0; y < tft.height()+radius; y+=radius*2) {
      tft.drawCircle(x, y, radius, color);
    }
  }
}

void testtriangles() {
  tft.fillScreen(ST77XX_BLACK);
  uint16_t color = 0xF800;
  int t;
  int w = tft.width()/2;
  int x = tft.height()-1;
  int y = 0;
  int z = tft.width();
  for(t = 0 ; t <= 15; t++) {
    tft.drawTriangle(w, y, y, x, z, x, color);
    x-=4;
    y+=4;
    z-=4;
    color+=100;
  }
}

void testroundrects() {
  tft.fillScreen(ST77XX_BLACK);
  uint16_t color = 100;
  int i;
  int t;
  for(t = 0 ; t <= 4; t+=1) {
    int x = 0;
    int y = 0;
    int w = tft.width()-2;
    int h = tft.height()-2;
    for(i = 0 ; i <= 16; i+=1) {
      tft.drawRoundRect(x, y, w, h, 5, color);
      x+=2;
      y+=3;
      w-=4;
      h-=6;
      color+=1100;
    }
    color+=100;
  }
}

void tftPrintTest() {
  tft.setTextWrap(false);
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(0, 30);
  tft.setTextColor(ST77XX_RED);
  tft.setTextSize(1);
  tft.println("Hello World!");
  tft.setTextColor(ST77XX_YELLOW);
  tft.setTextSize(2);
  tft.println("Hello World!");
  tft.setTextColor(ST77XX_GREEN);
  tft.setTextSize(3);
  tft.println("Hello World!");
  tft.setTextColor(ST77XX_BLUE);
  tft.setTextSize(4);
  tft.print(1234.567);
  delay(1500);
  tft.setCursor(0, 0);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(0);
  tft.println("Hello World!");
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_GREEN);
  tft.print(p, 6);
  tft.println(" Want pi?");
  tft.println(" ");
  tft.print(8675309, HEX); // print 8,675,309 out in HEX!
  tft.println(" Print HEX!");
  tft.println(" ");
  tft.setTextColor(ST77XX_WHITE);
  tft.println("Sketch has been");
  tft.println("running for: ");
  tft.setTextColor(ST77XX_MAGENTA);
  tft.print(millis() / 1000);
  tft.setTextColor(ST77XX_WHITE);
  tft.print(" seconds.");
}

void mediabuttons() {
  // play
  tft.fillScreen(ST77XX_BLACK);
  tft.fillRoundRect(25, 10, 78, 60, 8, ST77XX_WHITE);
  tft.fillTriangle(42, 20, 42, 60, 90, 40, ST77XX_RED);
  delay(500);
  // pause
  tft.fillRoundRect(25, 90, 78, 60, 8, ST77XX_WHITE);
  tft.fillRoundRect(39, 98, 20, 45, 5, ST77XX_GREEN);
  tft.fillRoundRect(69, 98, 20, 45, 5, ST77XX_GREEN);
  delay(500);
  // play color
  tft.fillTriangle(42, 20, 42, 60, 90, 40, ST77XX_BLUE);
  delay(50);
  // pause color
  tft.fillRoundRect(39, 98, 20, 45, 5, ST77XX_RED);
  tft.fillRoundRect(69, 98, 20, 45, 5, ST77XX_RED);
  // play color
  tft.fillTriangle(42, 20, 42, 60, 90, 40, ST77XX_GREEN);
}
 
