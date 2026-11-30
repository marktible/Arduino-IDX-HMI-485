// CP53_WiFi_ADC_Client: Connect to CP52 local AP and fetch ADC via HTTP
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
uint32_t last=0;
void setup(){
  Serial.begin(115200);WiFi.mode(WIFI_STA);
  // Match CP52; use a dedicated local practice AP.
  WiFi.begin("IDX-Practice","Practice123");
}
void loop(){
  uint32_t now=millis();
  if(now-last<2000)return;last=now;
  if(WiFi.status()!=WL_CONNECTED){Serial.println("Waiting for AP");return;}
  HTTPClient http;
  http.setConnectTimeout(500);http.setTimeout(500);
  WiFiClient client;
  String url="http://"+WiFi.gatewayIP().toString()+"/";
  if(http.begin(client,url)){
    int status=http.GET();
    if(status==200)Serial.println(http.getString());else Serial.printf("HTTP error=%d\n",status);
    http.end();
  }
}
