// CP54_Modbus_CRC16: Compute Modbus CRC16 of a test request, no bus needed
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>

uint16_t modbusCRC(const uint8_t *p,size_t len){
  uint16_t crc=0xFFFF;
  for(size_t i=0;i<len;++i){
    crc^=p[i];
    for(uint8_t bit=0;bit<8;++bit)crc=(crc&1)?(crc>>1)^0xA001:crc>>1;
  }
  return crc;
}
void setup(){
  Serial.begin(115200);
  const uint8_t request[]={1,3,0,0,0,1}; // ID1, FC3, address 0, 1 register
  uint16_t crc=modbusCRC(request,sizeof(request));
  Serial.printf("CRC=0x%04X wire=%02X %02X\n",unsigned(crc),unsigned(crc&255),unsigned(crc>>8));
}
void loop(){}
