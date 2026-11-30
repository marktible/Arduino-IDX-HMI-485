// CP19_MovingAverage: Rolling 8-sample ADC average
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>

constexpr int N=8;
int samples[N]={},position=0,sum=0,filled=0;
void setup(){Serial.begin(115200);analogReadResolution(12);}
void loop(){
  int raw=analogRead(A0);sum-=samples[position];samples[position]=raw;sum+=raw;
  position=(position+1)%N;if(filled<N)++filled;
  Serial.printf("%d,%d\n",raw,sum/filled);delay(50);
}
