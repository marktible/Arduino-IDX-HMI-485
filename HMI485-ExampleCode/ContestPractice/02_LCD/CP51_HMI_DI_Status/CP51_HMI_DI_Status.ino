// CP51_HMI_DI_Status: Read HMI CH422G DI0/DI1 in serial console
// HMI-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <esp_display_panel.hpp>
#include <lvgl.h>
#include <lvgl_v8_port.h>
using namespace esp_panel::drivers;
using namespace esp_panel::board;
Board *board=nullptr;
void initPanel(){
  board=new Board();
  board->init();
  auto lcd=board->getLCD();
  lcd->configFrameBufferNumber(LVGL_PORT_DISP_BUFFER_NUM);
  auto lcd_bus=lcd->getBus();
  static_cast<BusRGB *>(lcd_bus)->configRGB_BounceBufferSize(lcd->getFrameWidth()*10);
  if(!board->begin()){Serial.println("Board init failed");while(true)delay(1000);}
  lvgl_port_init(board->getLCD(),board->getTouch());
}
esp_expander::CH422G *expander=nullptr;
uint32_t last=0;
void setup(){
  Serial.begin(115200);initPanel();
  expander=static_cast<esp_expander::CH422G *>(board->getIO_Expander()->getBase());
  if(!expander){Serial.println("No IO expander");return;}
  expander->init();expander->begin();expander->enableAllIO_Input();
}
void loop(){
  uint32_t now=millis();
  if(expander&&now-last>=200){
    last=now;Serial.printf("DI0=%d DI1=%d\n",int(expander->digitalRead(0)),int(expander->digitalRead(5)));
  }
}
