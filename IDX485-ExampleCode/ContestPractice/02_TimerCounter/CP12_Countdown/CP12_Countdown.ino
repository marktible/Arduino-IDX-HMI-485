// CP12_Countdown: 5 second non-blocking countdown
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
Button start(1);
bool running=false;
uint32_t since=0,last=0;
void setup(){Serial.begin(115200);initRGB();start.begin();}
void loop(){
  uint32_t now=millis();
  if(start.pressed(now)){running=true;since=now;last=now-1000;rgb(255,128,0);}
  if(running&&now-since>=5000){running=false;rgb(0,255,0);Serial.println("DONE");}
  if(running&&now-last>=1000){last=now;Serial.println((5000-(now-since)+999)/1000);}
}
