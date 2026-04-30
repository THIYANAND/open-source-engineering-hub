# WorkFlow
The system begins by collecting data from sensors such as temperature, humidity, current, and motion. This data is processed by the ESP32 and transmitted to the cloud database in real time.
The web dashboard retrieves this data and displays it continuously. Users can monitor live values and analyze trends using graphical representations.
The system evaluates power consumption to detect peak load conditions and standby power wastage. When such conditions occur, alerts are generated and sent to the user through Telegram.
At the same time, the system performs automation by controlling loads based on priority. Non-critical loads may be turned off during high consumption periods, while critical loads remain active.
Energy usage is calculated over time, and a billing system generates a real-time electricity bill, which can be exported as a PDF and used for payment.
