# Contest practice / ตัวอย่างซ้อมแข่ง ปวส.

เปิดสเก็ตช์ทีละโฟลเดอร์ใน Arduino IDE; ไม่ต้องรวมทุกไฟล์ .ino เข้าด้วยกัน. ชุดนี้เพิ่มใหม่ ไม่แก้ไฟล์เดิม.

## Hardware / setup

- IDX ESP32-C5: GPIO27 NeoPixel; JST GPIO1/A0 กับ GPIO6/A5 (3.3V); DI 0/23/24, DO 8/9/10. GPIO1/A0 เป็นขาเดียวกัน! ตัวอย่าง VR + ปุ่มใช้ A0 และ GPIO6 แยกกัน.
- GPIO6 PWM ใช้โมดูล LED 3.3V เท่านั้น; CP07 ใช้ไฟแสดงสถานะบนบอร์ด ไม่ต่อโหลดภายนอก. DI ให้ใช้วงจรที่ตรวจแล้ว; ตรวจสถานะ boot strap GPIO0 ตามบอร์ดจริง.
- ASCII RS485: IDX Serial2 RX4 TX5 / HMI Serial1 RX43 TX44, 115200 8N1. ขั้ว +A ↔ A+, −B ↔ B−, S.GND ↔ G ตามฉลาก. ห้ามต่อไฟเลี้ยงเข้าขั้วสื่อสาร. ปิดชุดที่ตรวจแล้วก่อนเสียบสาย. ใช้ทีละ host, ทีละ protocol, ไม่ส่งข้อความทดสอบไปชุดเครื่องจักรจริง.
- Modbus RTU ในตัวอย่างใช้ 9600 8N1, server ID3, holding registers 0,1 (zero based). ASCII ไม่ใช่ Modbus.
- I2C scanner ใช้ SDA/SCL ตาม board variant ต้องตรวจสอบกับ IDX ก่อน; sensor ต้องรองรับ 3.3V.
- Arduino Sketchbook location = root ของ repo เพื่อให้เจอ libraries; เลือก ESP32-C5 สำหรับ IDX, ESP32-S3 สำหรับ HMI ตาม INEX. CP43–45 ใช้ LCD/touch และ LVGL config ของ repository; ไม่ต้อง export EEZ.
- ตัวอย่างปุ่ม active LOW, debounce 25ms; sensor pulse ต้องยาวพอ. Serial Monitor 115200 baud, ส่ง LF หรือ CRLF.
- ใช้ชุดสัญญาณที่ครูตรวจแล้ว; ไม่เดินไฟ AC หรือขับมอเตอร์/แขนกลโดยตรง. CP37/39 จำลอง, CP38 อ่านสถานะ O103 เท่านั้น ไม่ใช้คำสั่งเคลื่อนที่. CP39 เป็น mock ไม่ใช่ emulator ครบทุกคำสั่ง.
- CP34: s=start, c=simulate count, r=reset. CP35: s=stop, m=manual, a=auto. CP37: s=start, r=reset.
- ทดสอบคู่: CP23 หรือ CP40 ↔ CP28; CP30/31/46 ↔ CP41 หรือ CP44; CP32 ↔ CP33/42; CP38 ↔ CP39. ใช้ทีละคู่. CP46 ตอบสนอง RUN/STOP/RESET จาก HMI + timeout; CP30 แค่ส่ง count, CP31 แค่แสดง mode.
- CP41: กด m สลับ mode, r ขอ reset. CP44: ปุ่ม touchscreen RUN/STOP และ RESET. CP38: กด s จาก USB แล้วอ่าน raw status. CP39: กด 0/1/2 สลับ status.
- ตัวอย่างเป็นโจทย์ฝึก ไม่ใช่ข้อสอบจริง; ทดสอบกับ board package, อุปกรณ์ และ polarity จริงก่อนใช้.

- CP48 OLED ต้องเป็น SSD1306 128×64 I2C address 0x3C (เปลี่ยนตามรุ่นจริง) และรองรับ 3.3V. CP49 เริ่มช่วงนับด้วย s. CP50 ส่ง SET=2048 จาก USB. CP52/53 เป็น Wi-Fi AP ภายในวงฝึก ใช้รหัสตัวอย่างและเปลี่ยนก่อนใช้งาน; ไม่เชื่อม Internet.

## Index
| Board | Sketch | Topic |
|---|---|---|
| IDX | [CP01_RGB_Blink](IDX485-ExampleCode/ContestPractice/01_GPIO/CP01_RGB_Blink/CP01_RGB_Blink.ino) | Blink onboard NeoPixel without delay |
| IDX | [CP02_TrafficLight](IDX485-ExampleCode/ContestPractice/01_GPIO/CP02_TrafficLight/CP02_TrafficLight.ino) | 3-state red/yellow/green LED |
| IDX | [CP03_ButtonLevel](IDX485-ExampleCode/ContestPractice/01_GPIO/CP03_ButtonLevel/CP03_ButtonLevel.ino) | GPIO1 active-low button and LED |
| IDX | [CP04_ButtonToggle](IDX485-ExampleCode/ContestPractice/01_GPIO/CP04_ButtonToggle/CP04_ButtonToggle.ino) | Debounced toggle on GPIO1 |
| IDX | [CP05_ButtonCounter](IDX485-ExampleCode/ContestPractice/01_GPIO/CP05_ButtonCounter/CP05_ButtonCounter.ino) | Count one per stable press |
| IDX | [CP06_DI_Monitor](IDX485-ExampleCode/ContestPractice/01_GPIO/CP06_DI_Monitor/CP06_DI_Monitor.ino) | Monitor configured isolated DI pins 0,23,24 |
| IDX | [CP07_DO_Indicators](IDX485-ExampleCode/ContestPractice/01_GPIO/CP07_DO_Indicators/CP07_DO_Indicators.ino) | Onboard DO indicators only, no external loads |
| IDX | [CP08_ShortLongPress](IDX485-ExampleCode/ContestPractice/01_GPIO/CP08_ShortLongPress/CP08_ShortLongPress.ino) | Short vs long press, 1 second threshold |
| IDX | [CP09_ResetCounter5s](IDX485-ExampleCode/ContestPractice/02_TimerCounter/CP09_ResetCounter5s/CP09_ResetCounter5s.ino) | Reset count after 5 seconds without a new press |
| IDX | [CP10_UpDownCounter](IDX485-ExampleCode/ContestPractice/02_TimerCounter/CP10_UpDownCounter/CP10_UpDownCounter.ino) | GPIO1 increments, GPIO6 decrements |
| IDX | [CP11_Stopwatch](IDX485-ExampleCode/ContestPractice/02_TimerCounter/CP11_Stopwatch/CP11_Stopwatch.ino) | Start/pause on GPIO1, reset on GPIO6 |
| IDX | [CP12_Countdown](IDX485-ExampleCode/ContestPractice/02_TimerCounter/CP12_Countdown/CP12_Countdown.ino) | 5 second non-blocking countdown |
| IDX | [CP13_OneShot](IDX485-ExampleCode/ContestPractice/02_TimerCounter/CP13_OneShot/CP13_OneShot.ino) | 1500ms LED one-shot pulse |
| IDX | [CP14_MultipleTimers](IDX485-ExampleCode/ContestPractice/02_TimerCounter/CP14_MultipleTimers/CP14_MultipleTimers.ino) | 250ms LED blink and 1000ms heartbeat |
| IDX | [CP15_ADC_Percent](IDX485-ExampleCode/ContestPractice/03_Analog/CP15_ADC_Percent/CP15_ADC_Percent.ino) | A0 12-bit ADC as percent |
| IDX | [CP16_VR_PWM](IDX485-ExampleCode/ContestPractice/03_Analog/CP16_VR_PWM/CP16_VR_PWM.ino) | A0 controls GPIO6 PWM LED module |
| IDX | [CP17_PWM_Fade](IDX485-ExampleCode/ContestPractice/03_Analog/CP17_PWM_Fade/CP17_PWM_Fade.ino) | Non-blocking triangular PWM fade on GPIO6 |
| IDX | [CP18_ADC_Hysteresis](IDX485-ExampleCode/ContestPractice/03_Analog/CP18_ADC_Hysteresis/CP18_ADC_Hysteresis.ino) | Two thresholds prevent LED flicker |
| IDX | [CP19_MovingAverage](IDX485-ExampleCode/ContestPractice/03_Analog/CP19_MovingAverage/CP19_MovingAverage.ino) | Rolling 8-sample ADC average |
| IDX | [CP20_ADC_Calibration](IDX485-ExampleCode/ContestPractice/03_Analog/CP20_ADC_Calibration/CP20_ADC_Calibration.ino) | Min/max capture and GPIO6 save |
| IDX | [CP21_PhotogateCounter](IDX485-ExampleCode/ContestPractice/03_Analog/CP21_PhotogateCounter/CP21_PhotogateCounter.ino) | Count beam breaks on GPIO6, active LOW pulse >=25ms |
| IDX | [CP22_I2C_Scanner](IDX485-ExampleCode/ContestPractice/03_Analog/CP22_I2C_Scanner/CP22_I2C_Scanner.ino) | Scan I2C addresses using board variant SDA/SCL |
| IDX | [CP23_PingResponder](IDX485-ExampleCode/ContestPractice/04_RS485/CP23_PingResponder/CP23_PingResponder.ino) | ASCII PING/PONG responder |
| IDX | [CP24_Echo](IDX485-ExampleCode/ContestPractice/04_RS485/CP24_Echo/CP24_Echo.ino) | Bounded line echo |
| IDX | [CP25_RGB_Commands](IDX485-ExampleCode/ContestPractice/04_RS485/CP25_RGB_Commands/CP25_RGB_Commands.ino) | RED GREEN BLUE OFF commands via RS485 |
| IDX | [CP26_ADC_Query](IDX485-ExampleCode/ContestPractice/04_RS485/CP26_ADC_Query/CP26_ADC_Query.ino) | Respond READ? with A0 ADC |
| IDX | [CP27_USB_Ping](IDX485-ExampleCode/ContestPractice/04_RS485/CP27_USB_Ping/CP27_USB_Ping.ino) | Pass only fixed PING from USB to RS485 |
| IDX | [CP28_HeartbeatTimeout](IDX485-ExampleCode/ContestPractice/04_RS485/CP28_HeartbeatTimeout/CP28_HeartbeatTimeout.ino) | Non-blocking PING/PONG timeout and RGB status |
| IDX | [CP29_AddressFilter](IDX485-ExampleCode/ContestPractice/04_RS485/CP29_AddressFilter/CP29_AddressFilter.ino) | Accept @03PING and @03SET=0..255 |
| IDX | [CP30_HMI_Counter](IDX485-ExampleCode/ContestPractice/04_RS485/CP30_HMI_Counter/CP30_HMI_Counter.ino) | Send GPIO6 count to existing o131 HMI GUI |
| IDX | [CP31_HMI_ReplyParser](IDX485-ExampleCode/ContestPractice/04_RS485/CP31_HMI_ReplyParser/CP31_HMI_ReplyParser.ino) | Parse mode,count,reset plus trailing ok |
| IDX | [CP32_Modbus_ADC_Server](IDX485-ExampleCode/ContestPractice/05_Modbus/CP32_Modbus_ADC_Server/CP32_Modbus_ADC_Server.ino) | RTU ID3, Hreg0 ADC, Hreg1 threshold |
| IDX | [CP33_Modbus_ADC_Client](IDX485-ExampleCode/ContestPractice/05_Modbus/CP33_Modbus_ADC_Client/CP33_Modbus_ADC_Client.ino) | Read two holding registers asynchronously |
| IDX | [CP34_BatchTarget](IDX485-ExampleCode/ContestPractice/06_Integrated/CP34_BatchTarget/CP34_BatchTarget.ino) | VR target, count, 5 second idle reset and DONE |
| IDX | [CP35_ManualAuto](IDX485-ExampleCode/ContestPractice/06_Integrated/CP35_ManualAuto/CP35_ManualAuto.ino) | Manual/auto/stop state machine with RGB |
| IDX | [CP36_AlarmLatch](IDX485-ExampleCode/ContestPractice/06_Integrated/CP36_AlarmLatch/CP36_AlarmLatch.ino) | Analog alarm latch and acknowledge |
| IDX | [CP37_SimulatedPickSequence](IDX485-ExampleCode/ContestPractice/06_Integrated/CP37_SimulatedPickSequence/CP37_SimulatedPickSequence.ino) | PICK TRANSFER PLACE simulated with RGB only |
| IDX | [CP38_Mirobot_Status](IDX485-ExampleCode/ContestPractice/06_Integrated/CP38_Mirobot_Status/CP38_Mirobot_Status.ino) | Read-only O103 status probe; no motion or output commands |
| IDX | [CP39_MockMirobot](IDX485-ExampleCode/ContestPractice/06_Integrated/CP39_MockMirobot/CP39_MockMirobot.ino) | Mock O103 response on second board, no robot needed |
| HMI | [CP40_HMI_PingResponder](HMI485-ExampleCode/ContestPractice/01_RS485/CP40_HMI_PingResponder/CP40_HMI_PingResponder.ino) | HMI UART1 PING/PONG responder |
| HMI | [CP41_HMI_CounterMock](HMI485-ExampleCode/ContestPractice/01_RS485/CP41_HMI_CounterMock/CP41_HMI_CounterMock.ino) | Emulate @99o131 GUI response on serial console |
| HMI | [CP42_HMI_Modbus_Client](HMI485-ExampleCode/ContestPractice/01_RS485/CP42_HMI_Modbus_Client/CP42_HMI_Modbus_Client.ino) | Read two registers on HMI console |
| HMI | [CP43_HMI_TouchCounter](HMI485-ExampleCode/ContestPractice/02_LCD/CP43_HMI_TouchCounter/CP43_HMI_TouchCounter.ino) | LVGL standalone touch counter + reset |
| HMI | [CP44_HMI_Dashboard](HMI485-ExampleCode/ContestPractice/02_LCD/CP44_HMI_Dashboard/CP44_HMI_Dashboard.ino) | LVGL RS485 counter dashboard RUN STOP RESET |
| HMI | [CP45_HMI_Slider](HMI485-ExampleCode/ContestPractice/02_LCD/CP45_HMI_Slider/CP45_HMI_Slider.ino) | LVGL slider and value label |
| IDX | [CP46_HMI_BatchController](IDX485-ExampleCode/ContestPractice/06_Integrated/CP46_HMI_BatchController/CP46_HMI_BatchController.ino) | GPIO6 counter, HMI run/reset, watchdog, NeoPixel |
| IDX | [CP47_PulseInterval](IDX485-ExampleCode/ContestPractice/03_Analog/CP47_PulseInterval/CP47_PulseInterval.ino) | Measure beam-break interval in milliseconds |
| IDX | [CP48_OLED_ADC](IDX485-ExampleCode/ContestPractice/03_Analog/CP48_OLED_ADC/CP48_OLED_ADC.ino) | SSD1306 OLED shows A0 and percent |
| IDX | [CP49_PressWindow](IDX485-ExampleCode/ContestPractice/02_TimerCounter/CP49_PressWindow/CP49_PressWindow.ino) | Count presses in a fixed 10 second test window |
| IDX | [CP50_Serial_Setpoint](IDX485-ExampleCode/ContestPractice/06_Integrated/CP50_Serial_Setpoint/CP50_Serial_Setpoint.ino) | Set ADC threshold through USB command SET=0..4095 |
| HMI | [CP51_HMI_DI_Status](HMI485-ExampleCode/ContestPractice/02_LCD/CP51_HMI_DI_Status/CP51_HMI_DI_Status.ino) | Read HMI CH422G DI0/DI1 in serial console |
| IDX | [CP52_WiFi_AP_ADC](IDX485-ExampleCode/ContestPractice/07_Network/CP52_WiFi_AP_ADC/CP52_WiFi_AP_ADC.ino) | Local Wi-Fi AP with read-only HTTP ADC page |
| IDX | [CP53_WiFi_ADC_Client](IDX485-ExampleCode/ContestPractice/07_Network/CP53_WiFi_ADC_Client/CP53_WiFi_ADC_Client.ino) | Connect to CP52 local AP and fetch ADC via HTTP |
| IDX | [CP54_Modbus_CRC16](IDX485-ExampleCode/ContestPractice/05_Modbus/CP54_Modbus_CRC16/CP54_Modbus_CRC16.ino) | Compute Modbus CRC16 of a test request, no bus needed |

## Validation

- 54 sketches checked with host C++17 syntax checks using Arduino/library API mocks.
- Host logic tests passed for CP09 (debounce, 5-second reset, millis wraparound), CP29 (bounded parser/address), CP31 (HMI frame validation), CP46 (counter/reset/watchdog) and CP54 (CRC16 known vectors).
- No ESP32 Arduino CLI/core or hardware available during development. These checks are not a substitute for compiling with the actual board package and performing a supervised bench test.
