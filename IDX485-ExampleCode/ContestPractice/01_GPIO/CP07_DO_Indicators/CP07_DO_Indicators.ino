// CP07_DO_Indicators: Onboard DO indicators only, no external loads
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>

const int pins[]={8,9,10}; // INEX examples: active LOW
void setup(){for(int pin:pins){digitalWrite(pin,HIGH);pinMode(pin,OUTPUT);}}
void loop(){for(int pin:pins){digitalWrite(pin,LOW);delay(400);digitalWrite(pin,HIGH);}}
