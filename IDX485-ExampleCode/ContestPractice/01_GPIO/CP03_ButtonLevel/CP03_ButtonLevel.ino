// CP03_ButtonLevel: GPIO1 active-low button and LED
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }
void setup(){initRGB(); pinMode(1,INPUT_PULLUP);}
void loop(){bool p=digitalRead(1)==LOW; rgb(p?0:255,p?255:0,0); delay(20);}
