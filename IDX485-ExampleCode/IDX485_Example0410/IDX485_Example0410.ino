
void setup() {
  Serial.begin(115200);

  pinMode(4, INPUT_PULLUP);

  Serial2.begin(115200, SERIAL_8N1, 4, 5);
  Serial2.setTimeout(100);
}

void loop() {
  if (Serial2.available() > 0) {
    String msg = Serial2.readStringUntil('\n');
    msg.trim();

    Serial.println(msg);

    Serial2.println("Received: " + msg);
  }
}
