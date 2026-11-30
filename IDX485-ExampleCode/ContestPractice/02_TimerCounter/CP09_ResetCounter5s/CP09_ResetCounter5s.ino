// CP09_ResetCounter5s: Reset count after 5 seconds without a new press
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
Button button(6);
uint32_t count=0,lastPress=0;
void setup(){Serial.begin(115200);initRGB();button.begin();rgb(255,0,0);}
void loop(){
  uint32_t now=millis();
  if(count&&now-lastPress>=5000){count=0;Serial.println("Reset");rgb(255,0,0);}
  if(button.pressed(now)){
    if(count<9999) ++count;
    lastPress=now;Serial.println(count);rgb(count>=5?0:255,count>=5?255:0,0);
  }
}
