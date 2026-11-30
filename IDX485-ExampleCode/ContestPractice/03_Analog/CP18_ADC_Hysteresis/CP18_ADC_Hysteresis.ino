// CP18_ADC_Hysteresis: Two thresholds prevent LED flicker
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }
bool above=false;
void setup(){initRGB();analogReadResolution(12);}
void loop(){int x=analogRead(A0);if(x>=2400)above=true;else if(x<=2000)above=false;rgb(above?255:0,above?0:255,0);delay(50);}
