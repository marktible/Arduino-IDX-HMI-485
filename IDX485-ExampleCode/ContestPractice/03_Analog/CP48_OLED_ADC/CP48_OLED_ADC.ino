// CP48_OLED_ADC: SSD1306 OLED shows A0 and percent
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128,64,&Wire,-1);
bool ready=false;
uint32_t last=0;
void setup(){
  Serial.begin(115200);analogReadResolution(12);
  Wire.begin(); // Confirm SDA/SCL and display voltage with actual module.
  ready=display.begin(SSD1306_SWITCHCAPVCC,0x3C);
  if(!ready)Serial.println("OLED not found; check address/connection");
}
void loop(){
  if(!ready)return;
  uint32_t now=millis();if(now-last<200)return;last=now;
  int x=analogRead(A0);
  display.clearDisplay();display.setTextColor(SSD1306_WHITE);display.setTextSize(2);
  display.setCursor(0,0);display.print("ADC ");display.println(x);
  display.setCursor(0,30);display.print(map(x,0,4095,0,100));display.print("%");display.display();
}
