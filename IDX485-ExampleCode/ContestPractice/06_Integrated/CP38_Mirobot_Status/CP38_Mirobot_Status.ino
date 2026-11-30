// CP38_Mirobot_Status: Read-only O103 status probe; no motion or output commands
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
LineReader rx;
uint32_t last=0;
bool waiting=false;
void setup(){initBus();Serial.println("Send s to request status");}
void loop(){
  uint32_t now=millis();
  if(rx.poll(Serial2)){Serial.println(rx.data);waiting=false;}
  if(waiting&&now-last>=1000){waiting=false;Serial.println("No status reply");}
  if(Serial.available()&&Serial.read()=='s'&&!waiting){waiting=true;last=now;Serial2.println("@01O103");}
}
