// CP32_Modbus_ADC_Server: RTU ID3, Hreg0 ADC, Hreg1 threshold
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <ModbusRTU.h>
ModbusRTU mb;
uint32_t last=0;
void setup(){Serial.begin(115200);Serial2.begin(9600,SERIAL_8N1,4,5);mb.begin(&Serial2);mb.slave(3);mb.addHreg(0,0,2);analogReadResolution(12);}
void loop(){
  mb.task();uint32_t now=millis();
  if(now-last>=100){last=now;int raw=analogRead(A0);mb.Hreg(0,raw);mb.Hreg(1,raw>=2048);}
  yield();
}
