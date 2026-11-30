// CP49_PressWindow: Count presses in a fixed 10 second test window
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
uint32_t start=0,count=0;
bool running=false;
void setup(){Serial.begin(115200);gate.begin();initRGB();}
void loop(){
  uint32_t now=millis();bool hit=gate.pressed(now);
  if(Serial.available()&&Serial.read()=='s'&&!running){running=true;start=now;count=0;rgb(0,0,255);}
  if(!running)return;
  if(now-start>=10000){running=false;Serial.printf("Total: %lu\n",(unsigned long)count);rgb(0,255,0);}
  else if(hit)++count;
}
