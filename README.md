![Illustration of a small solar monitor overlooking rice fields at sunrise](./images/field-station.svg)

# Solar-powered IoT field station · ESP32

[Manikanta Mommileti](https://github.com/manikanta-nitw)  ·  [Project directory](https://github.com/manikanta-nitw#project-directory)

**Can you still check soil and weather conditions when the network is down?** I designed this station to show readings on the device and save a history on an SD card. The ESP32 sketch handles those two jobs locally.

[Open the firmware](https://github.com/manikanta-nitw/olar-Powered-IoT-Environmental-Monitoring-and-Data-Logging-System-Using-ESP32/blob/main/esp32_main.ino) · [Inspect the circuit](./images/Solar_ckt_Diagram.jpg) · [Explore the web dashboard](./index.html) · [Present in 90 seconds](#present-in-90-seconds)

*The cover is AI-generated concept art. The screen examples use illustrative readings. The circuit drawing and dashboard preview come from the original project.*

## 01 — Follow a reading

![Sensor inputs, ESP32 processing, OLED and SD outputs, and the separate solar power path](./images/station-flow.svg)

Take the soil probe as an example. The ESP32 reads the voltage on **GPIO 34** as an ADC count. The same number appears on the soil screen and in the next scheduled log entry. Converting it to a moisture percentage would require calibration against known soil conditions.

<details>
<summary><strong>Open the circuit drawing and pin map</strong></summary>

![Original circuit drawing for the solar monitor](./images/Solar_ckt_Diagram.jpg)

| Part | Connection in the sketch | What it contributes |
|---|---|---|
| DHT22 | GPIO 4 | Air temperature and relative humidity |
| BMP280 | I2C · 0x76 | Temperature and pressure |
| Soil probe and light sensor | GPIO 34 and 35 | Two raw ADC values |
| DS3231 | I2C | Date and time for each record |
| SSD1306 OLED | I2C · 0x3C | 128 × 64 pixel display |
| Keypad via PCF8574 | I2C · 0x20 | Selects the active view |
| SD module | SPI · clock 18, MISO 19, MOSI 23, CS 5 | Appends records to local storage |

The power design pairs a 6 V panel with a solar charging module and a 3.7 V Li-ion cell. The drawing shows the intended architecture. Continuous runtime and battery life would need a measured power budget.

[Pin definitions](https://github.com/manikanta-nitw/olar-Powered-IoT-Environmental-Monitoring-and-Data-Logging-System-Using-ESP32/blob/main/esp32_main.ino#L10-L38) · [Peripheral setup](https://github.com/manikanta-nitw/olar-Powered-IoT-Environmental-Monitoring-and-Data-Logging-System-Using-ESP32/blob/main/esp32_main.ino#L50-L93) · [Original system concept](./images/Functional_block_diagram.jpg)

</details>

## 02 — Change the screen without changing the record

![Illustrative keypad views for air, soil and light, pressure, storage and device health](./images/oled-views.svg)

Press **1** to see soil and light, then **4** to check system health. The keypad changes what the OLED shows. The firmware continues reading the other sensors in the background.

[See the keypad and display logic](https://github.com/manikanta-nitw/olar-Powered-IoT-Environmental-Monitoring-and-Data-Logging-System-Using-ESP32/blob/main/esp32_main.ino#L95-L165)

## 03 — Read one line of data

When storage is available, the firmware uses the elapsed time from `millis()` to append a row to `/env_log.txt` about every **10 seconds**. The real-time clock supplies the date and time.

**Illustrative record** · The file stores values in this order, without a header.

```text
2026-01-12 09:12:10,28.40,64.00,1860,2430,28.10,1008.20
```

| Timestamp | DHT °C | RH | Soil ADC | Light ADC | BMP °C | Pressure |
|---|---:|---:|---:|---:|---:|---:|
| 09:12:10 | 28.40 | 64% | 1860 | 2430 | 28.10 | 1008.20 hPa |

The two temperatures come from different sensors. Keeping both readings makes disagreement visible during review.

[Open the timer and file-writing code](https://github.com/manikanta-nitw/olar-Powered-IoT-Environmental-Monitoring-and-Data-Logging-System-Using-ESP32/blob/main/esp32_main.ino#L167-L187)

## 04 — Diagnose a missing record

![Different responses to a DHT read error, SD file-open failure, unavailable clock and OLED startup failure](./images/faults.svg)

**The screen is updating, but the file has stopped growing.** First check the storage view. If the sketch cannot open the file, it clears `sdOK`. This blocks further logging attempts while the display loop keeps running. The current sketch checks the card again at startup.

<details>
<summary><strong>What the status flags can and cannot tell you</strong></summary>

- A DHT read error can clear after a successful reading. Invalid readings can still appear in the file as missing numeric values.
- RTC and BMP status primarily reflect startup checks. A responding clock can still have an incorrect date.
- Opening a file is only one part of saving a record. The sketch does not verify how many bytes were written.
- A useful next test would compare the number of expected and saved rows after a storage interruption.

[Inspect the sensor checks](https://github.com/manikanta-nitw/olar-Powered-IoT-Environmental-Monitoring-and-Data-Logging-System-Using-ESP32/blob/main/esp32_main.ino#L98-L117) · [Inspect the storage failure branch](https://github.com/manikanta-nitw/olar-Powered-IoT-Environmental-Monitoring-and-Data-Logging-System-Using-ESP32/blob/main/esp32_main.ino#L174-L187)

</details>

## 05 — Where the dashboard fits

The [web app](https://github.com/manikanta-nitw/olar-Powered-IoT-Environmental-Monitoring-and-Data-Logging-System-Using-ESP32/blob/main/index.html#L1426-L1450) listens for new entries under `sensorData` in Firebase Realtime Database and supports CSV export. The published ESP32 sketch demonstrates local acquisition, display and SD logging. The device-to-Firebase uploader, offline replay and battery telemetry are outside this sketch.

<details>
<summary><strong>See the original dashboard preview and integration notes</strong></summary>

![Original web dashboard preview](./images/Web_Dashboard.jpg)

The browser export contains timestamp, temperature, humidity, soil, light and pressure. The SD record includes a second temperature field. An integration check should establish which temperature the dashboard displays and how it represents an invalid value.

</details>

## Present in 90 seconds

**Start at the field illustration.** “I built this around a simple requirement. Someone standing at the station should be able to read the sensors and keep a local history even without Wi-Fi.”

**Point to the signal path.** “The ESP32 combines digital weather sensors with analog soil and light inputs. I’ll follow the soil reading. It comes in on GPIO 34, appears on the OLED and goes into the SD file as a raw value.”

**Switch to the keypad illustration.** “The person using the station chooses what to see. That choice doesn’t change which values get saved. The real-time clock timestamps each row, and the firmware schedules a write about every ten seconds.”

**Finish with the storage fault.** “A working screen doesn’t prove that readings are being saved. I separated those states so the user can see a storage failure while still checking live conditions. The next improvement I’d test is automatic recovery when the card becomes available again.”

---

[GitHub portfolio](https://github.com/manikanta-nitw) · MIT License
