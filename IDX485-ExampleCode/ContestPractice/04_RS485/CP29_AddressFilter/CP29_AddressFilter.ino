// CP29_AddressFilter: Accept @03PING and @03SET=0..255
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
LineReader rx;
void setup(){initBus();initRGB();}
void loop(){
  if(!rx.poll(Serial2)||strncmp(rx.data,"@03",3))return;
  if(!strcmp(rx.data+3,"PING")){Serial2.println("@03PONG");return;}
  unsigned n;
  if(!strncmp(rx.data+3,"SET=",4)&&parseNumber(rx.data+7,255,n)){rgb(0,0,uint8_t(n));Serial2.println("@03OK");}
  else Serial2.println("@03ERR");
}
