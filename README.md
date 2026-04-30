# Smart Energy Optimization & Automation System
This project is an IoT-based smart energy management system designed to monitor, analyze, and optimize electricity consumption in real time. It integrates sensors, automation, and a web-based dashboard to provide intelligent insights, alerts, and control over electrical loads.
The system is built with a focus on real-world usability, enabling users to track their energy consumption, reduce wastage, and manage loads efficiently through automation and smart notifications.

## About This Project
This project integrates hardware components such as the DHT11 sensor for temperature and humidity monitoring, an ACS712 current sensor for measuring current consumption, and a PIR motion sensor for detecting human presence. A relay module is used to control electrical loads including a 9W bulb and a DC motor acting as a fan.
The ESP32 microcontroller acts as the central unit, collecting sensor data and sending it to a cloud database. A web dashboard retrieves this data in real time and presents it in a user-friendly format. The system is designed to be scalable and adaptable for smart homes and energy-efficient environments.

## System Overview
The architecture of the system follows a simple IoT pipeline where sensor data is collected, transmitted to the cloud, and visualized on a web dashboard. The system also integrates alert mechanisms and automation features to enhance efficiency.

**Sensors → ESP32 → Cloud (Firebase) → Web Dashboard → Alerts & Automation**

## Features
- Real-time monitoring of temperature, humidity, voltage, current, and power consumption  
- Live web dashboard with continuously updating data  
- Graphical visualization of energy usage (power vs time)  
- Smart billing system with real-time electricity cost calculation  
- PDF generation of electricity bills  
- UPI QR code generation for direct payment (Google Pay, PhonePe, etc.)  
- Telegram-based alert system for notifications  
- Peak load detection and alert mechanism  
- Smart cutoff for non-critical loads  
- Standby power wastage detection  
- Motion-based automation using PIR sensor  

## Smart Load Management
The system introduces a priority-based load management mechanism where devices are categorized into critical and non-critical loads. For example, the fan is treated as a critical load, while the bulb is considered non-critical.
During peak load conditions, the system can automatically turn off non-critical loads while ensuring that critical devices continue to operate. This helps in maintaining efficiency and preventing unnecessary energy consumption.

## Smart Alerts & Notifications
The system continuously monitors power consumption and detects abnormal conditions such as peak load or standby power wastage. When such events occur, it sends real-time notifications to the user through Telegram.
These alerts help users take immediate action and stay informed about their energy usage patterns.

## Billing & Payment Integration
A key feature of the system is its ability to generate real-time electricity bills. Based on power consumption over time, the system calculates energy units and estimates the cost.
The generated bill can be exported as a PDF file directly from the dashboard. Additionally, a UPI-based QR code is generated, enabling users to make instant payments through platforms like Google Pay.

## How It Works
The system operates by continuously collecting data from sensors and transmitting it to a cloud database. The web dashboard retrieves this data in real time and displays it to the user.
The system also analyzes the data to detect peak load conditions, standby power usage, and other patterns. Based on these insights, it triggers alerts, performs automation actions, and updates the billing system.

## Technologies Used
- ESP32 (IoT Controller)  
- Firebase Realtime Database  
- HTML, CSS, JavaScript  
- Chart.js (data visualization)  
- jsPDF (PDF generation)  
- Telegram Bot API (notifications)  
- UPI QR integration (payments)  

## Project Screenshots
<p align="center">
  <b>Dashboard | Dashboard2| Dashboard3 | Dashboard4 | Raw_routing | Telegram_interface </b><br><br>
  <img src="assets/dashboard.jpeg" width="300"/>
  <img src="assets/dashboard2.jpeg" width="300"/>
  <img src="assets/dashboard3.jpeg" width="300"/>
  <img src="assets/dashboard4.jpeg" width="300"/>
  <img src="assets/raw_routing.jpeg" width="300"/>
  <img src="assets/telegram_interface.jpeg" width="300"/>
</p>

## Future Scope
The system can be further enhanced with advanced features such as AI-based energy prediction, mobile application support, integration with smart grids, and voice assistant compatibility.

## License
This project is developed for educational and hackathon purposes.
