// CP45_HMI_Slider: LVGL slider and value label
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
lv_obj_t *valueLabel;
void onSlider(lv_event_t *e){
  lv_obj_t *slider=lv_event_get_target(e);
  lv_label_set_text_fmt(valueLabel,"Value: %d",(int)lv_slider_get_value(slider));
}
void setup(){
  Serial.begin(115200);initPanel();lvgl_port_lock(-1);
  valueLabel=lv_label_create(lv_scr_act());lv_label_set_text(valueLabel,"Value: 0");lv_obj_align(valueLabel,LV_ALIGN_CENTER,0,-55);
  lv_obj_t *slider=lv_slider_create(lv_scr_act());lv_obj_set_width(slider,240);lv_obj_center(slider);lv_slider_set_range(slider,0,100);
  lv_obj_add_event_cb(slider,onSlider,LV_EVENT_VALUE_CHANGED,nullptr);lvgl_port_unlock();
}
void loop(){delay(10);}
