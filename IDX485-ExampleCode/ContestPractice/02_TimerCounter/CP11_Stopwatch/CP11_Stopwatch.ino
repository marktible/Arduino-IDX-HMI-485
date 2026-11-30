// CP11_Stopwatch: Start/pause on GPIO1, reset on GPIO6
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
Button start(1),reset(6);
bool running=false;
uint32_t elapsed=0,started=0,lastPrint=0;
void setup(){Serial.begin(115200);start.begin();reset.begin();}
void loop(){
  uint32_t now=millis();
  if(start.pressed(now)){if(running) elapsed+=now-started;else started=now;running=!running;}
  if(reset.pressed(now)){elapsed=0;started=now;}
  if(now-lastPrint>=200){lastPrint=now;Serial.println((elapsed+(running?now-started:0))/1000.0,1);}
}
