// CP47_PulseInterval: Measure beam-break interval in milliseconds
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
uint32_t previous=0;
bool seen=false;
void setup(){Serial.begin(115200);gate.begin();}
void loop(){
  uint32_t now=millis();
  if(gate.pressed(now)){
    if(seen)Serial.printf("interval=%lu ms\n",(unsigned long)(now-previous));
    previous=now;seen=true;
  }
}
