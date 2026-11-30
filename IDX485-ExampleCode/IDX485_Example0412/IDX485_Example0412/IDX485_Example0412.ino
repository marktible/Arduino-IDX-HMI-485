#include <Mirobot.h>

RS485_Mirobot arm;

void setup() {
  Serial.begin(115200);

  arm.rs485Init(1, 115200, 4, 5);
  arm.setSerialMonitoring(1);
  arm.setCmdTimeout(1000);
}

void loop() {
  arm.sendMsg("O103", ON);
  delay(1000);
}