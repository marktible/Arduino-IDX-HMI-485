// CP33_Modbus_ADC_Client: Read two holding registers asynchronously
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <ModbusRTU.h>
ModbusRTU mb;
uint16_t values[2];
uint32_t last=0;
bool reply(Modbus::ResultCode event,uint16_t id,void *data){
  if(event==Modbus::EX_SUCCESS)Serial.printf("ADC=%u,high=%u\n",unsigned(values[0]),unsigned(values[1]));
  else Serial.printf("Error=%u\n",unsigned(event));
  return true;
}
void setup(){Serial.begin(115200);Serial2.begin(9600,SERIAL_8N1,4,5);mb.begin(&Serial2);mb.master();}
void loop(){
  mb.task();uint32_t now=millis();
  if(!mb.slave()&&now-last>=500){last=now;mb.readHreg(3,0,values,2,reply);}
  yield();
}
