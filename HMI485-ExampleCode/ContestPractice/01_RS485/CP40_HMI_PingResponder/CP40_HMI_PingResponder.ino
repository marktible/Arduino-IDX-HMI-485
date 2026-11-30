// CP40_HMI_PingResponder: HMI UART1 PING/PONG responder
// HMI-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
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
LineReader rx;
void setup(){initBus();}
void loop(){if(rx.poll(Serial1)&&!strcmp(rx.data,"PING"))Serial1.println("PONG");}
