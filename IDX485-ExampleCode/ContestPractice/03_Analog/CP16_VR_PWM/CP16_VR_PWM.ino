// CP16_VR_PWM: A0 controls GPIO6 PWM LED module
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>

void setup(){analogReadResolution(12);pinMode(6,OUTPUT);analogWrite(6,0);}
void loop(){analogWrite(6,map(analogRead(A0),0,4095,0,255));delay(20);}
