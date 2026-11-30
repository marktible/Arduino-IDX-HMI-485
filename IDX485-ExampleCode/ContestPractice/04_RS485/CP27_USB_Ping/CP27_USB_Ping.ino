// CP27_USB_Ping: Pass only fixed PING from USB to RS485
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
void initBus() { Serial.begin(115200); Serial2.begin(115200,SERIAL_8N1,4,5); }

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
LineReader rx,usb;
void setup(){initBus();Serial.println("Type PING");}
void loop(){
  if(usb.poll(Serial)&&!strcmp(usb.data,"PING"))Serial2.println("PING");
  if(rx.poll(Serial2))Serial.println(rx.data);
}
