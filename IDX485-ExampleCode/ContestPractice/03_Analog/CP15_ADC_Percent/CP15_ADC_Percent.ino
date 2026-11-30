// CP15_ADC_Percent: A0 12-bit ADC as percent
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>

void setup(){Serial.begin(115200);analogReadResolution(12);}
void loop(){int x=analogRead(A0);Serial.printf("raw=%d percent=%ld\n",x,map(constrain(x,0,4095),0,4095,0,100));delay(200);}
