# Hardware
The hardware setup consists of multiple sensors and control components connected to the ESP32 microcontroller.
The DHT11 sensor is used to measure temperature and humidity. The ACS712 current sensor measures current flow through electrical loads, which is used to calculate power consumption. A voltage sensing module is used to monitor voltage levels.
A PIR motion sensor detects human presence and enables automation such as turning the fan on or off. A relay module is used to control electrical loads, including a 9W bulb and a DC motor acting as a fan.
The fan is considered a critical load, while the bulb is treated as a non-critical load. A buzzer is included to provide audible alerts during peak load conditions.
