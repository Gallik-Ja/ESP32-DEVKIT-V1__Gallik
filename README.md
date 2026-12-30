I purchased the ELEGOO Super Starter Kit for ESP32, which included an ESP32 DEVKIT V1. 
I wanted a larger display than the OLED one provided in the kit. 
Consequently, I bought a . To my surprise, I couldn't find any projects covering how to connect a 2.8" ST7789 to an ESP32 V1.
After a long search and some experimentation, I managed to get the display working using the Adafruit "Graphictest ST7789" library.
The 2.8" display had inverted colors and a different pinout.
As a result, I created two projects for the ESP32 V1: a clock and a color test. These projects were based on the original Adafruit "Graphictest ST7789" example. 
I hope my projects serve as inspiration.
