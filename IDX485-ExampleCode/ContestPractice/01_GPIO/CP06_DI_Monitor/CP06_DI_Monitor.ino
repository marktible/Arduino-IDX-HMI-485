// CP06_DI_Monitor: Monitor configured isolated DI pins 0,23,24
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>

void setup(){Serial.begin(115200);pinMode(0,INPUT_PULLUP);pinMode(23,INPUT_PULLUP);pinMode(24,INPUT_PULLUP);}
void loop(){Serial.printf("DI0=%d DI23=%d DI24=%d\n",digitalRead(0),digitalRead(23),digitalRead(24));delay(200);}
