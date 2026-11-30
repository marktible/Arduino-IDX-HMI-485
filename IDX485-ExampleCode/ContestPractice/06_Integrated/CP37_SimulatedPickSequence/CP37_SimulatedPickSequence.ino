// CP37_SimulatedPickSequence: PICK TRANSFER PLACE simulated with RGB only
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }
enum Stage{IDLE,PICK,TRANSFER,PLACE,COMPLETE};
Stage stage=IDLE;
uint32_t since=0;
void transition(Stage next,uint32_t now){
  stage=next;since=now;
  switch(stage){
    case IDLE:rgb(0,0,0);Serial.println("IDLE");break;
    case PICK:rgb(255,128,0);Serial.println("PICK (simulation)");break;
    case TRANSFER:rgb(0,0,255);Serial.println("TRANSFER (simulation)");break;
    case PLACE:rgb(128,0,255);Serial.println("PLACE (simulation)");break;
    case COMPLETE:rgb(0,255,0);Serial.println("COMPLETE");break;
  }
}
void setup(){initRGB();Serial.begin(115200);}
void loop(){
  uint32_t now=millis();
  if(Serial.available()){char c=Serial.read();if(c=='r')transition(IDLE,now);if(c=='s'&&stage==IDLE)transition(PICK,now);}
  if(now-since<1000)return;
  if(stage==PICK)transition(TRANSFER,now);else if(stage==TRANSFER)transition(PLACE,now);else if(stage==PLACE)transition(COMPLETE,now);
}
