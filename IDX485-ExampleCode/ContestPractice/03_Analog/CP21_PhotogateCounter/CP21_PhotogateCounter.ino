// CP21_PhotogateCounter: Count beam breaks on GPIO6, active LOW pulse >=25ms
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
// Debounce active-low input. One event per stable press.
struct Button {
  int pin;
  bool raw = HIGH, stable = HIGH;
  uint32_t changed = 0;
  explicit Button(int p):pin(p) {}
  void begin() {
    pinMode(pin, INPUT_PULLUP);
    raw = stable = digitalRead(pin);
    changed = millis();
  }
  bool pressed(uint32_t now) {
    bool sample = digitalRead(pin);
    if (sample != raw) { raw = sample; changed = now; }
    if (raw != stable && uint32_t(now - changed) >= 25) {
      stable = raw;
      return stable == LOW;
    }
    return false;
  }
};
Button gate(6);
uint32_t count=0;
void setup(){Serial.begin(115200);gate.begin();}
void loop(){if(gate.pressed(millis())) Serial.println(++count);}
