# Architecture 
The system follows a wifi-connected IoT architecture where data flows from sensors to the user interface through a structured pipeline.
Sensors collect real-time data and send it to the ESP32 microcontroller. The ESP32 processes this data and transmits it to a cloud database such as Firebase. The web dashboard retrieves this data continuously and displays it to the user.
The architecture also includes a decision layer where conditions such as peak load or standby power are detected. Based on these conditions, the system triggers alerts, notifications, or automation actions like switching off non-critical loads.
This architecture ensures scalability, real-time performance, and seamless integration between hardware and software components.
