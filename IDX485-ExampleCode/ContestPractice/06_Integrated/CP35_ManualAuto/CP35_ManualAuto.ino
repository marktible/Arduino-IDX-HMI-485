// CP35_ManualAuto: Manual/auto/stop state machine with RGB
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }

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
enum Mode{STOPPED,MANUAL,AUTO};
Mode mode=STOPPED;
Button button(1);
bool on=false;
uint32_t last=0;
void setup(){initRGB();button.begin();Serial.begin(115200);}
void loop(){
  uint32_t now=millis();bool hit=button.pressed(now);
  if(Serial.available()){
    char c=Serial.read();
    if(c=='s'||c=='m'||c=='a'){mode=c=='m'?MANUAL:c=='a'?AUTO:STOPPED;on=false;last=now;rgb(0,0,0);}
  }
  if(mode==MANUAL&&hit){on=!on;rgb(0,on?255:0,0);}
  if(mode==AUTO&&now-last>=500){last=now;on=!on;rgb(0,0,on?255:0);}
}
