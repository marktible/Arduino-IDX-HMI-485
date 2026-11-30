// CP20_ADC_Calibration: Min/max capture and GPIO6 save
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
Button save(6);
int minimum=4095,maximum=0;
bool calibrated=false;
void setup(){Serial.begin(115200);analogReadResolution(12);save.begin();}
void loop(){
  int x=analogRead(A0);
  if(!calibrated){minimum=min(minimum,x);maximum=max(maximum,x);}
  if(save.pressed(millis())){
    if(calibrated){calibrated=false;minimum=4095;maximum=0;}
    else if(maximum-minimum>=100) calibrated=true;
  }
  if(calibrated)Serial.println(map(constrain(x,minimum,maximum),minimum,maximum,0,100));
  else Serial.printf("calibrate min=%d max=%d\n",minimum,maximum);
  delay(10);
}
