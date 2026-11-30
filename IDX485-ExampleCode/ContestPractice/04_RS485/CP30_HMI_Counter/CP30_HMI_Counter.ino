// CP30_HMI_Counter: Send GPIO6 count to existing o131 HMI GUI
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
void initBus() { Serial.begin(115200); Serial2.begin(115200,SERIAL_8N1,4,5); }

#include <cstring>
#include <cstdio>
// Bounded parser: CR or LF terminates a frame; drop oversized frames.
struct LineReader {
  char data[96] = {};
  size_t length = 0;
  bool dropping = false;
  bool poll(Stream &port) {
    for (uint8_t i=0; i<64 && port.available(); ++i) {
      int v=port.read();
      if(v<0) break;
      char c=char(v);
      if(c=='\r'||c=='\n') {
        if(dropping) { dropping=false; length=0; continue; }
        if(!length) continue;
        data[length]='\0'; length=0; return true;
      }
      if(dropping) continue;
      if(length>=sizeof(data)-1 || c=='\0') {
        dropping=true; length=0; continue;
      }
      data[length++]=c;
    }
    return false;
  }
};
Button button(6);
LineReader rx;
uint32_t count=0,sentAt=0;
bool awaiting=false;
void setup(){initBus();button.begin();sentAt=millis()-500;}
void loop(){
  uint32_t now=millis();
  if(button.pressed(now)&&count<9999)++count;
  if(rx.poll(Serial2)){Serial.println(rx.data);awaiting=false;}
  if(awaiting&&now-sentAt>=350){awaiting=false;Serial.println("HMI timeout");}
  if(!awaiting&&now-sentAt>=500){sentAt=now;awaiting=true;Serial2.print("@99o131=");Serial2.println(count);}
}
