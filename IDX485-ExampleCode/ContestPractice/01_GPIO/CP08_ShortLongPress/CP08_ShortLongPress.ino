// CP08_ShortLongPress: Short vs long press, 1 second threshold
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
Button button(1);
uint32_t downSince=0;
bool tracking=false;
void setup(){Serial.begin(115200);initRGB();button.begin();}
void loop(){
  uint32_t now=millis();
  if(button.pressed(now)){downSince=now;tracking=true;}
  if(tracking&&button.stable==HIGH){
    tracking=false;bool longPress=now-downSince>=1000;
    Serial.println(longPress?"LONG":"SHORT");rgb(longPress?255:0,0,longPress?0:255);
  }
}
