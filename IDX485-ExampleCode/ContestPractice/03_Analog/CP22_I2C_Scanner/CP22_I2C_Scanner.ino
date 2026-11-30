// CP22_I2C_Scanner: Scan I2C addresses using board variant SDA/SCL
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Wire.h>
void setup(){
  Serial.begin(115200);
  // Confirm SDA/SCL for the installed IDX board variant before use.
  Wire.begin();Wire.setClock(100000);
}
void loop(){
  int found=0;
  for(uint8_t a=1;a<127;++a){
    Wire.beginTransmission(a);
    if(Wire.endTransmission()==0){Serial.printf("0x%02X\n",a);++found;}
  }
  Serial.printf("Found %d\n",found);delay(2000);
}
