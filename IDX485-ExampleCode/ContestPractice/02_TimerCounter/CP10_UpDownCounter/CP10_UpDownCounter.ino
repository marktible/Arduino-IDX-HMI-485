// CP10_UpDownCounter: GPIO1 increments, GPIO6 decrements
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
Button up(1),down(6);
int count=0;
void setup(){Serial.begin(115200);up.begin();down.begin();}
void loop(){
  uint32_t now=millis();bool u=up.pressed(now),d=down.pressed(now);
  if(u!=d){count=constrain(count+(u?1:-1),0,99);Serial.println(count);}
}
