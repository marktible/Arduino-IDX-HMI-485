
#include <Adafruit_NeoPixel.h>

Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);

bool isOn = false;
int oldState = HIGH;

void setup() {
  led.begin();
  led.setBrightness(20);
  led.clear();
  led.show();
  pinMode(6, INPUT_PULLUP);
}

void loop() {
  int state = digitalRead(6);

  if (state == LOW && oldState == HIGH) {
    isOn = !isOn;

    if (isOn) {
      led.setPixelColor(0, led.Color(255, 0, 0));
    } else {
      led.clear();
    }

    led.show();
  }

  oldState = state;
  delay(30);
}
