// CP43_HMI_TouchCounter: LVGL standalone touch counter + reset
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
lv_obj_t *label;
unsigned count=0;
void refresh(){lv_label_set_text_fmt(label,"Count: %u",count);}
void onCount(lv_event_t *e){if(count<9999)++count;refresh();}
void onReset(lv_event_t *e){count=0;refresh();}
void makeButton(const char *s,int x,lv_event_cb_t cb){
  lv_obj_t *b=lv_btn_create(lv_scr_act());lv_obj_set_size(b,120,64);lv_obj_align(b,LV_ALIGN_CENTER,x,50);
  lv_obj_add_event_cb(b,cb,LV_EVENT_CLICKED,nullptr);
  lv_obj_t *l=lv_label_create(b);lv_label_set_text(l,s);lv_obj_center(l);
}
void setup(){
  Serial.begin(115200);initPanel();lvgl_port_lock(-1);
  label=lv_label_create(lv_scr_act());lv_obj_align(label,LV_ALIGN_CENTER,0,-40);refresh();
  makeButton("COUNT",-85,onCount);makeButton("RESET",85,onReset);lvgl_port_unlock();
}
void loop(){delay(10);}
