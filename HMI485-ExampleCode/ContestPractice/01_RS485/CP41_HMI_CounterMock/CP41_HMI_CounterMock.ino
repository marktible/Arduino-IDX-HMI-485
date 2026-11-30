// CP41_HMI_CounterMock: Emulate @99o131 GUI response on serial console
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
unsigned count=0,mode=0;
bool reset=false;
void setup(){initBus();Serial.println("m toggles mode, r resets");}
void loop(){
  if(Serial.available()){char c=Serial.read();if(c=='m')mode=!mode;if(c=='r'){count=0;reset=true;}}
  if(rx.poll(Serial1)&&!strncmp(rx.data,"@99o131=",8)){
    unsigned value;if(!parseNumber(rx.data+8,9999,value))return;
    count=reset?0:value;
    Serial1.printf("%u,%u,%uok\r\n",mode,count,unsigned(reset));reset=false;
  }
}
