// CP34_BatchTarget: VR target, count, 5 second idle reset and DONE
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
Button gate(6);
enum Mode{CONFIG,RUN,DONE};
Mode mode=CONFIG;
int target=5,count=0;
uint32_t lastEvent=0;
void setup(){initRGB();Serial.begin(115200);gate.begin();analogReadResolution(12);rgb(255,0,0);}
void loop(){
  uint32_t now=millis();bool hit=gate.pressed(now);
  if(mode==CONFIG)target=map(analogRead(A0),0,4095,1,10);
  if(Serial.available()){
    char c=Serial.read();
    if(c=='s'&&mode!=RUN){mode=RUN;count=0;lastEvent=now;rgb(0,0,255);}
    if(c=='r'){mode=CONFIG;count=0;rgb(255,0,0);}
    if(c=='c')hit=true;
  }
  if(mode!=RUN)return;
  if(count&&now-lastEvent>=5000){count=0;Serial.println("Reset");}
  if(hit){++count;lastEvent=now;Serial.printf("%d/%d\n",count,target);if(count>=target){mode=DONE;rgb(0,255,0);}}
}
