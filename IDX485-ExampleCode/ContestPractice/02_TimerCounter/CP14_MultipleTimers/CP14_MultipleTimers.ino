// CP14_MultipleTimers: 250ms LED blink and 1000ms heartbeat
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }
uint32_t blinkAt=0,printAt=0;
bool on=false;
void setup(){initRGB();Serial.begin(115200);}
void loop(){
  uint32_t now=millis();
  if(now-blinkAt>=250){blinkAt=now;on=!on;rgb(0,0,on?255:0);}
  if(now-printAt>=1000){printAt=now;Serial.println(now/1000);}
}
