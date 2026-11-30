
#include <Adafruit_NeoPixel.h>

Adafruit_NeoPixel led(1, 27, NEO_GRB + NEO_KHZ800);

const int SW_COUNT = 6;
const int SW_START = 1; // ใส่ GPIO เมื่อยืนยันผังขาแล้ว
const int VR = A0;

int count = 0;
int target = 5;

int oldCount = HIGH;
int oldStart = HIGH;

// 0 = STOP, 1 = RUN, 2 = DONE
int mode = 0;

unsigned long lastPress = 0;
unsigned long lastSend = 0;

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 4, 5);

  pinMode(SW_COUNT, INPUT_PULLUP);
  if (SW_START >= 0) {
    pinMode(SW_START, INPUT_PULLUP);
  }

  analogReadResolution(12);
  led.begin();
  led.setBrightness(20);
}

void loop() {
  unsigned long now = millis();

  int swCount = digitalRead(SW_COUNT);
  int swStart = HIGH;

  if (SW_START >= 0) {
    swStart = digitalRead(SW_START);
  }

  bool startPressed = 
    swStart == LOW && oldStart == HIGH;

  bool countPressed =
    swCount == LOW && oldCount == HIGH;

  oldStart = swStart;
  oldCount = swCount;

  // ทดสอบด้วย Serial Monitor
  if (Serial.available()) {
    char cmd = Serial.read();

    if (cmd == 's') startPressed = true;
    if (cmd == 'c') countPressed = true;
    if (cmd == 'r') count = 0;
  }

  // อ่านจำนวนเป้าหมายก่อนเริ่มงาน
  if (mode != 1) {
    target = map(analogRead(VR), 0, 4095, 1, 10);
  }

  // Start / Stop
  if (startPressed) {
    if (mode == 1) {
      mode = 0;
    } else {
      count = 0;
      mode = 1;
      lastPress = now;
    }
  }

  // Reset Counter หลังไม่มีการกด 5 วินาที
  if (mode == 1 && count > 0 &&
      now - lastPress >= 5000) {
    count = 0;
  }

  // นับชิ้นงาน
  if (mode == 1 && countPressed) {
    count++;
    lastPress = now;

    if (count >= target) {
      mode = 2;
    }
  }

  // ควบคุม RGB
  if (mode == 0) {
    led.setPixelColor(0, led.Color(255, 0, 0));
  } else if (mode == 1) {
    led.setPixelColor(0, led.Color(0, 255, 0));
  } else {
    led.setPixelColor(0, led.Color(0, 0, 255));
  }

  led.show();

  // ส่งข้อมูลทุก 500 ms
  if (now - lastSend >= 500) {
    lastSend = now;

    String msg = String(count) + "," +
                 String(target) + "," +
                 String(mode);

    Serial.println(msg);
    Serial2.println(msg);
  }

  delay(30);
}
