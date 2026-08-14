# ESP32 Sensor Web Dashboard

A small ESP32 project that serves a local webpage with a live analog sensor reading.

## Hardware

- ESP32 development board
- Potentiometer or analog sensor
- Sensor output connected to GPIO 34

## Run it

1. Put your Wi-Fi name and password into the two placeholders at the top of the sketch. Do not commit real credentials.
2. Upload esp32_sensor_web_dashboard.ino.
3. Open the Serial Monitor at 115200 baud.
4. Visit the printed local IP address on a device connected to the same Wi-Fi network.

This intentionally keeps the web server simple so the data flow is easy to understand.