// CP52_WiFi_AP_ADC: Local Wi-Fi AP with read-only HTTP ADC page
// IDX-485 practice: use low-voltage signal modules and indicator LEDs only.
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
WebServer server(80);
void setup(){
  Serial.begin(115200);analogReadResolution(12);
  WiFi.mode(WIFI_AP);
  // Local practice network; change password before using.
  if(!WiFi.softAP("IDX-Practice","Practice123")){Serial.println("AP failed");return;}
  Serial.println(WiFi.softAPIP().toString());
  server.on("/",HTTP_GET,[]{
    char body[64];snprintf(body,sizeof(body),"ADC=%d\n",analogRead(A0));
    server.send(200,"text/plain",body);
  });
  server.begin();
}
void loop(){server.handleClient();delay(1);}
