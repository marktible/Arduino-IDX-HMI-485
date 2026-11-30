// CP44_HMI_Dashboard: LVGL RS485 counter dashboard RUN STOP RESET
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
void initBus() { Serial.begin(115200); Serial1.begin(115200,SERIAL_8N1,43,44); }

#include <cstring>
#include <cstdio>
// Bounded parser: CR or LF terminates a frame; drop oversized frames.
struct LineReader {
  char data[96] = {};
  size_t length = 0;
  bool dropping = false;
  bool poll(Stream &port) {
    for (uint8_t i=0; i<64 && port.available(); ++i) {
      int v=port.read();
      if(v<0) break;
      char c=char(v);
      if(c=='\r'||c=='\n') {
        if(dropping) { dropping=false; length=0; continue; }
        if(!length) continue;
        data[length]='\0'; length=0; return true;
      }
      if(dropping) continue;
      if(length>=sizeof(data)-1 || c=='\0') {
        dropping=true; length=0; continue;
      }
      data[length++]=c;
    }
    return false;
  }
};

bool parseNumber(const char *s, unsigned limit, unsigned &out) {
  if (!*s) return false;
  unsigned n=0;
  for (; *s; ++s) {
    if (*s<'0'||*s>'9') return false;
    unsigned digit=unsigned(*s-'0');
    if (digit>limit || n>(limit-digit)/10) return false;
    n=n*10+digit;
  }
  out=n; return true;
}
LineReader rx;
lv_obj_t *counterLabel,*modeLabel;
unsigned count=0,mode=0;
bool reset=false;
void refresh(){lv_label_set_text_fmt(counterLabel,"Count: %u",count);lv_label_set_text(modeLabel,mode?"RUN":"STOP");}
void toggleMode(lv_event_t *e){mode=!mode;refresh();}
void resetCount(lv_event_t *e){reset=true;count=0;refresh();}
void makeButton(const char *s,int x,lv_event_cb_t cb){
  lv_obj_t *b=lv_btn_create(lv_scr_act());lv_obj_set_size(b,125,64);lv_obj_align(b,LV_ALIGN_CENTER,x,60);
  lv_obj_add_event_cb(b,cb,LV_EVENT_CLICKED,nullptr);
  lv_obj_t *l=lv_label_create(b);lv_label_set_text(l,s);lv_obj_center(l);
}
void setup(){
  initBus();initPanel();lvgl_port_lock(-1);
  counterLabel=lv_label_create(lv_scr_act());lv_obj_align(counterLabel,LV_ALIGN_CENTER,0,-50);
  modeLabel=lv_label_create(lv_scr_act());lv_obj_align(modeLabel,LV_ALIGN_CENTER,0,-10);
  makeButton("RUN / STOP",-85,toggleMode);makeButton("RESET",85,resetCount);refresh();lvgl_port_unlock();
}
void loop(){
  if(rx.poll(Serial1)&&!strncmp(rx.data,"@99o131=",8)){
    unsigned value;if(!parseNumber(rx.data+8,9999,value))return;
    lvgl_port_lock(-1);count=reset?0:value;refresh();
    unsigned m=mode,c=count,r=reset;reset=false;lvgl_port_unlock();
    Serial1.printf("%u,%u,%uok\r\n",m,c,r);
  }
  delay(1);
}
