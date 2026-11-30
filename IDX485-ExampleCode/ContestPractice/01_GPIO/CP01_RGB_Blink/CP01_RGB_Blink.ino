// CP01_RGB_Blink: Blink onboard NeoPixel without delay
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }
uint32_t last=0;
bool on=false;
void setup() { initRGB(); }
void loop() {
  uint32_t now=millis();
  if(now-last>=500) { last=now; on=!on; rgb(on?255:0,0,0); }
}
