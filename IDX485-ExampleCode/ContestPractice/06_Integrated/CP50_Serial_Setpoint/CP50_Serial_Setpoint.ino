// CP50_Serial_Setpoint: Set ADC threshold through USB command SET=0..4095
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }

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
unsigned threshold=2048;
uint32_t last=0;
void setup(){Serial.begin(115200);initRGB();analogReadResolution(12);}
void loop(){
  if(rx.poll(Serial)){
    unsigned value;
    if(!strncmp(rx.data,"SET=",4)&&parseNumber(rx.data+4,4095,value)){threshold=value;Serial.println("OK");}
    else Serial.println("ERR");
  }
  uint32_t now=millis();
  if(now-last>=100){
    last=now;bool high=unsigned(analogRead(A0))>=threshold;
    rgb(high?255:0,high?0:255,0);
  }
}
