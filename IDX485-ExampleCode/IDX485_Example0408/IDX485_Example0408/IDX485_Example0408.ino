
#include <Adafruit_NeoPixel.h>

Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(115200);
  led.begin();
  analogReadResolution(12);
}

void loop() {
  int vr = analogRead(A0);
  int brightness = map(vr, 0, 4095, 0, 255);

  led.setPixelColor(0, led.Color(brightness, 0, 0));
  led.show();

  Serial.println(vr);
  delay(50);
}
