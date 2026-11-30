// CP31_HMI_ReplyParser: Parse mode,count,reset plus trailing ok
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }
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

bool parseReply(char *s,unsigned &mode,unsigned &count,unsigned &reset){
  size_t len=strlen(s);
  if(len<2||strcmp(s+len-2,"ok"))return false;
  s[len-2]='\0';
  char *p=strchr(s,',');
  if(!p)return false;
  *p++='\0';
  char *q=strchr(p,',');
  if(!q)return false;
  *q++='\0';
  return parseNumber(s,1,mode)&&parseNumber(p,9999,count)&&parseNumber(q,1,reset);
}
LineReader rx;
uint32_t last=0;
void setup(){initBus();initRGB();}
void loop(){
  uint32_t now=millis();
  if(rx.poll(Serial2)){
    unsigned mode,count,reset;
    if(parseReply(rx.data,mode,count,reset)){
      rgb(mode?0:255,mode?255:0,0);
      Serial.printf("mode=%u count=%u reset=%u\n",mode,count,reset);
    }else Serial.println("Invalid reply");
  }
  if(now-last>=1000){last=now;Serial2.println("@99o131=123");}
}
