// CP46_HMI_BatchController: GPIO6 counter, HMI run/reset, watchdog, NeoPixel
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);
void rgb(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r,g,b));
  led.show();
}
void initRGB() { led.begin(); led.setBrightness(20); rgb(0,0,0); }

// Debounce active-low input. One event per stable press.
struct Button {
  int pin;
  bool raw = HIGH, stable = HIGH;
  uint32_t changed = 0;
  explicit Button(int p):pin(p) {}
  void begin() {
    pinMode(pin, INPUT_PULLUP);
    raw = stable = digitalRead(pin);
    changed = millis();
  }
  bool pressed(uint32_t now) {
    bool sample = digitalRead(pin);
    if (sample != raw) { raw = sample; changed = now; }
    if (raw != stable && uint32_t(now - changed) >= 25) {
      stable = raw;
      return stable == LOW;
    }
    return false;
  }
};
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
Button gate(6);
LineReader rx;
unsigned count=0;
bool running=false,awaiting=false,online=false;
uint32_t sent=0,lastEvent=0;
void paint(){rgb(!online?255:!running?255:0,online&&running?255:0,0);}
void setup(){initBus();initRGB();gate.begin();sent=millis()-500;paint();}
void loop(){
  uint32_t now=millis();bool hit=gate.pressed(now);
  if(awaiting&&now-sent>=350){
    awaiting=false;online=false;running=false;paint();Serial.println("HMI timeout");
  }
  if(rx.poll(Serial2)&&awaiting){
    unsigned mode,remoteCount,reset;
    if(parseReply(rx.data,mode,remoteCount,reset)){
      awaiting=false;online=true;running=mode;
      if(reset){count=0;lastEvent=now;}
      paint();
    }
  }
  if(running&&online){
    if(count&&now-lastEvent>=5000)count=0;
    if(hit){if(count<9999)++count;lastEvent=now;}
  }
  if(!awaiting&&now-sent>=500){sent=now;awaiting=true;Serial2.print("@99o131=");Serial2.println(count);}
}
