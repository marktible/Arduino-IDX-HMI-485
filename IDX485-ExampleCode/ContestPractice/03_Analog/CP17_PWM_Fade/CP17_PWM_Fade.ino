// CP17_PWM_Fade: Non-blocking triangular PWM fade on GPIO6
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>

int duty=0,step=5;
uint32_t last=0;
void setup(){pinMode(6,OUTPUT);analogWrite(6,0);}
void loop(){
  uint32_t now=millis();if(now-last<20)return;
  last=now;duty+=step;
  if(duty>=255||duty<=0){duty=constrain(duty,0,255);step=-step;}
  analogWrite(6,duty);
}
