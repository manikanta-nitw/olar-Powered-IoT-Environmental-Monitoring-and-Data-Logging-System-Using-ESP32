# 🌞 Solar-Powered IoT Environmental Monitoring & Data Logging System using ESP32

This project is a fully functional **solar-powered IoT monitoring station** built using an **ESP32 microcontroller**, capable of collecting multiple environmental parameters, displaying them locally, and uploading data to a cloud dashboard.
## 📜 INTRODUCTION:
This project presents a complete instrumentation system designed to
monitor environmental and soil parameters using an ESP32
microcontroller. The system measures temperature, humidity, pressure,
soil moisture, ambient light, and battery voltage.
A Li-ion battery with a CN3056 solar charger ensures field autonomy.
Data is stored locally on an SD card and synchronized to Firebase Cloud
when Wi-Fi reconnects. The instrument includes fault detection, live
system health monitoring, and a mobile-style battery indicator. The
project demonstrates key EIE concepts such as transducer principles,
signal conditioning, ADC measurement, embedded processing,
communication protocols, and data visualization

##🎯 OBJECTIVES of the Instrumentation System :
• To design an autonomous environmental monitoring instrument.
• To implement interfacing of digital and analog sensors.
• To apply ADC measurement techniques for soil, light, and battery.
• To integrate SD card–based local storage and cloud
synchronization.
• To implement solar-powered continuous operation.
• To demonstrate real-time display, keypad control, and sensor-state
detection.


##🔍SYSTEM OVERVIEW
A solar-powered ESP32-based measurement system that:
• Acquires multi-domain sensor data
• Performs signal conditioning and ADC conversion
• Displays values on an OLED
• Logs to SD card for redundancy
• Uploads to Firebase database
• Shows dynamic system health, including a mobile-style battery
symbol
• Uses real-time clock for accurate timestamping


## 🚀 Features
- Solar-powered system with Li-ion battery charging
- ESP32-based IoT data acquisition
- Real-time sensor monitoring
- Data logging to SD card
- Firebase / Web Dashboard visualization
- OLED display for live readings
- Multiple sensors:
  - Temperature & Humidity (DHT)
  - Pressure (BMP280)
  - LDR Light Sensor
  - Soil Moisture Sensor
- Web dashboard for remote access
# 📡 Block Diagram
![Block Diagram](images/Functional_block_diagram.jpg)
# 🔌 Circuit Diagram
![Circuit Diagram](images/Solar_ckt_Diagram.jpg)
# Real Board Circuit
![Solar Charging Ckt](images/Real_ckt_Diagram.jpg)
# 🖥️ Web Dashboard Preview
![Dashboard](images/Web_Dashboard.jpg)
# 📁 Project Structure
# ⚙️ Firmware (ESP32)
The firmware reads sensors, performs ADC calibration, updates OLED display, logs to SD card, and uploads readings to the cloud.
> File: **esp32_main.ino**
# 🌐 Web Dashboard
The dashboard is built using HTML, CSS, and JavaScript to display sensor values in real-time.
> File: **index.html**
# 🛠️ Hardware Used
- ESP32 Dev Module
- DHT22 Sensor
- BMP280 Sensor
- Soil Moisture Sensor
- LDR Light Sensor
- OLED Display (I2C)
- SD Card Module
- CN3065 / Solar Charging Module
- 3.7V Li-ion Battery
- 6V Solar Panel
# 🌤️ Applications of the product:
1. Household & Smart Farming
• Automated home-garden irrigation using soil moisture data.
• Smart greenhouse monitoring (temperature, humidity, pressure).
• Light-intensity tracking for indoor/outdoor plant growth.
2. Industrial & Commercial
• Environmental monitoring in warehouses and storage units.
• Smart agriculture automation for commercial farms.
• Remote sensing in nurseries, plantations, and outdoor fields.
3. Research & Academic
• Long-term climatic data collection for research projects.
• Soil and humidity experiments in agricultural labs.
• Educational IoT demonstrations for engineering students.
4. Environmental & Remote Locations
• Off-grid weather stations powered by solar energy.
• Rural climate monitoring for early drought detection.
• Environmental sensing in forests, parks, and remote areas.
5. Smart City & Government
• Monitoring environmental conditions in public gardens.
• Microclimate data collection for urban planning initiatives.
• Integration into smart farming and rural development schemes.
6. Commercial IoT Deployment & Automation
• IoT telemetry nodes for agricultural automation companies.
• Smart irrigation controllers in commercial farms.
• Sensor hubs for large-scale crop monitoring and yield prediction.
# 🌞Advantages of the product made:
1. Fully IoT-Integrated System
The device uploads data to Firebase, enabling users to monitor environmental conditions from
anywhere in real-time via the cloud.
2. Autonomous Solar-Powered Operation
The system uses a CN3056 solar charger and Li-ion battery, allowing continuous off-grid
operation without manual charging.
3. Dual Data Storage (SD + Cloud)
Sensor data is logged locally on the SD card and automatically synchronized to Firebase when
Wi-Fi reconnects, ensuring zero data loss.
4. Multi-Sensor Monitoring
Combines temperature, humidity, pressure, soil moisture, battery level, and light intensity
measurements in a single compact unit.
5. Low Power and Highly Efficient
ESP32 deep-sleep compatibility, solar charging, and efficient sensors ensure long battery life
with minimal energy usage.
6. Fault Detection and System Status Monitoring
The system continuously checks sensor availability, battery health, SD card status, Wi-Fi
connection, and switches display indicators accordingly.
7. User-Friendly Display and Keypad
OLED screen provides real-time readings and device status, while the keypad allows user control
without reprogramming.
8. Highly Reliable Readings
Use of capacitive soil sensor, BMP280, and DHT22 ensures stable, precise, noise-free
measurements suitable for real deployment
##📉Limitations of the product:
• Requires Wi-Fi for cloud sync (but logs to SD card offline).
• Solar panel output varies with weather, affecting charging speed.
• Without waterproof casing, outdoor durability depends on enclosure quality.
• Analog sensors may require occasional calibration for best accuracy.
# 📄 License
This project is open-source and available under the **MIT License**.
