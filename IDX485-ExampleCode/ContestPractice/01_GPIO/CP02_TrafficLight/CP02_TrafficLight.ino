// CP02_TrafficLight: 3-state red/yellow/green LED
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }
const uint32_t duration[]={3000,1000,3000};
uint8_t state=0;
uint32_t since;
void paint() { rgb(state==2?0:255,state==0?0:255,0); }
void setup(){initRGB(); since=millis(); paint();}
void loop(){
  uint32_t now=millis();
  if(now-since>=duration[state]) { since=now; state=(state+1)%3; paint(); }
}
