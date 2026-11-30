#include <Adafruit_NeoPixel.h>

Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);

int count = 0;
int oldState = HIGH;
unsigned long lastPress = 0;

void setup() {
  Serial.begin(115200);
  pinMode(6, INPUT_PULLUP);

  led.begin();
  led.setBrightness(20);
}

void loop() {
  int state = digitalRead(6);

  // Reset เมื่อไม่มีการกดเป็นเวลา 5 วินาที
  if (count > 0 && millis() - lastPress >= 5000) {
    count = 0;
    Serial.println("Reset");
  }

  // ตรวจจับการกดปุ่ม
  if (state == LOW && oldState == HIGH) {
    count++;
    lastPress = millis();
    Serial.println(count);
  }

  oldState = state;

  if (count >= 5) {
    led.setPixelColor(0, led.Color(0, 255, 0));
  } else {
    led.setPixelColor(0, led.Color(255, 0, 0));
  }

  led.show();
  delay(30);
}
