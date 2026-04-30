#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_INA219.h>
#include <DHT.h>

// WIFI
const char* ssid = "Tyad";
const char* password = "iloveyou";

// FIREBASE
String firebaseHost = "https://projet2026-bf02c-default-rtdb.asia-southeast1.firebasedatabase.app/";

// TELEGRAM
String botToken = "8738459963:AAH9BK1IJ2-ZmvYcWyaMcK9rr5r-r9QaQ8c";
String chatID  = "1332644506";

// PINS
#define RELAY_PIN 5
#define IN1 18
#define IN2 19
#define ENA 23
#define DHTPIN 4
#define ACS_PIN 34

DHT dht(DHTPIN, DHT11);
Adafruit_INA219 ina219;

// VARIABLES
float acsOffset = 2.5;
int pwmChannel = 0;

bool fanState = false;
bool bulbState = false;

float PEAK_LIMIT = 50;
bool peakSent = false;
bool standbySent = false;

// BILLING
unsigned long demoStartTime = 0;
int demoBill = 0;

// ALERT
bool billAlertSent = false;
int BILL_LIMIT = 5;

// ---------- TELEGRAM ----------
void sendTelegram(String msg) {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  String url = "https://api.telegram.org/bot" + botToken +
               "/sendMessage?chat_id=" + chatID +
               "&parse_mode=HTML&text=" + msg;

  http.begin(client, url);
  http.GET();
  http.end();
}

// ---------- PAYMENT LINK ----------
void sendPaymentLink(int amount) {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;

  String upiLink = "upi://pay?pa=anandgameid-2@okaxis&pn=Energy&am=" 
                   + String(amount) + "&cu=INR";

  // SIMPLE MESSAGE (NO SPECIAL CHARACTERS)
  String message = "Payment Rs " + String(amount) + " " + upiLink;

  // Encode ONLY spaces
  message.replace(" ", "%20");

  String url = "https://api.telegram.org/bot" + botToken +
               "/sendMessage?chat_id=" + chatID +
               "&text=" + message;

  http.begin(client, url);

  int code = http.GET();
  Serial.println("Telegram Code: " + String(code));

  http.end();
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  dht.begin();
  ina219.begin();

  ledcAttachPin(ENA, pwmChannel);
  ledcSetup(pwmChannel, 5000, 8);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  digitalWrite(RELAY_PIN, LOW);

  calibrateACS();

  sendTelegram("🚀 System Started");
}

// ---------- CALIBRATION ----------
void calibrateACS() {
  float sum = 0;
  for (int i = 0; i < 200; i++) {
    int adc = analogRead(ACS_PIN);
    float v = (adc / 4095.0) * 3.3;
    sum += v;
    delay(5);
  }
  acsOffset = sum / 200.0;
}

// ---------- ACS ----------
float readBulbCurrent() {
  float sumSq = 0;
  for (int i = 0; i < 100; i++) {
    int adc = analogRead(ACS_PIN);
    float v = (adc / 4095.0) * 3.3;
    float current = (v - acsOffset) / 0.185;
    sumSq += current * current;
    delayMicroseconds(200);
  }
  float rms = sqrt(sumSq / 100.0);
  if (rms < 0.08) rms = 0;
  return rms;
}

// ---------- CONTROL ----------
void readControl() {
  HTTPClient http;
  http.begin(firebaseHost + "/control.json");

  if (http.GET() == 200) {
    String p = http.getString();

    bool newBulb = p.indexOf("\"bulb\":1") != -1;
    digitalWrite(RELAY_PIN, newBulb ? HIGH : LOW);

    if (newBulb != bulbState) {
      sendTelegram(newBulb ? "💡 Bulb ON" : "💡 Bulb OFF");
      bulbState = newBulb;
    }

    bool newFan = p.indexOf("\"fan\":1") != -1;

    if (newFan) {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);

      int speed = 150;
      int pos = p.indexOf("\"speed\":");
      if (pos != -1) speed = p.substring(pos + 8, pos + 11).toInt();

      if (speed < 120) speed = 120;
      ledcWrite(pwmChannel, speed);
    } else {
      ledcWrite(pwmChannel, 0);
    }

    if (newFan != fanState) {
      sendTelegram(newFan ? "🌀 Fan ON" : "🌀 Fan OFF");
      fanState = newFan;
    }
  }
  http.end();
}

// ---------- PAYMENT TRIGGER ----------
void checkPaymentTrigger() {
  HTTPClient http;
  http.begin(firebaseHost + "/control/send_payment.json");

  int code = http.GET();
  Serial.println("HTTP Code: " + String(code));

  if (code == 200) {

    String res = http.getString();
    Serial.println("Payment trigger value: " + res);

    if (res.indexOf("1") != -1) {

      Serial.println("TRIGGER DETECTED");

      sendPaymentLink(demoBill);

      delay(500);  // 🔥 IMPORTANT (prevents miss)

      HTTPClient http2;
      http2.begin(firebaseHost + "/control/send_payment.json");
      http2.addHeader("Content-Type", "application/json");
      http2.PUT("0");
      http2.end();
    }
  }

  http.end();
}

// ---------- PAYMENT DONE ----------
void checkPaymentDone() {
  HTTPClient http;
  http.begin(firebaseHost + "/control/payment_done.json");

  if (http.GET() == 200) {
    if (http.getString() == "1") {
      sendTelegram("✅ Payment Successful!");

      demoBill = 0;
      billAlertSent = false;

      HTTPClient http2;
      http2.begin(firebaseHost + "/control/payment_done.json");
      http2.addHeader("Content-Type", "application/json");
      http2.PUT("0");
      http2.end();
    }
  }
  http.end();
}

// ---------- LOOP ----------
void loop() {

  readControl();
  checkPaymentTrigger();
  checkPaymentDone();

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  float fanPower = ina219.getBusVoltage_V() * (ina219.getCurrent_mA()/1000.0);
  if (!fanState || fanPower < 1) fanPower = 0;

  float bulbPower = 230.0 * readBulbCurrent();
  if (!bulbState) bulbPower = 0;
  if (bulbPower > 20) bulbPower = 9;

  float totalPower = fanPower + bulbPower;

  // PEAK
  if (totalPower > PEAK_LIMIT && !peakSent) {
    sendTelegram("⚠ Peak Load! Auto cutoff");
    digitalWrite(RELAY_PIN, LOW);
    peakSent = true;
  }
  if (totalPower < PEAK_LIMIT - 5) peakSent = false;

  // STANDBY
  if (bulbPower > 0 && bulbPower < 3 && !standbySent) {
    sendTelegram("⚠ Standby Power Wastage");
    standbySent = true;
  }
  if (bulbPower == 0) standbySent = false;

  // BILL
  if (totalPower > 1) {
    if (demoStartTime == 0) demoStartTime = millis();

    if (millis() - demoStartTime >= 10000) {
      demoBill++;
      demoStartTime = millis();

      sendTelegram("💰 Bill Updated: ₹" + String(demoBill));

      if (demoBill >= BILL_LIMIT && !billAlertSent) {
        sendTelegram("⚠ Bill exceeded ₹" + String(BILL_LIMIT));
        billAlertSent = true;
      }
    }
  } else {
    demoStartTime = 0;
  }

  // FIREBASE
  HTTPClient http;
  http.begin(firebaseHost + "/data.json");
  http.addHeader("Content-Type", "application/json");

  String json = "{";
  json += "\"temperature\":" + String(temp) + ",";
  json += "\"humidity\":" + String(hum) + ",";
  json += "\"fan_power\":" + String(fanPower) + ",";
  json += "\"bulb_power\":" + String(bulbPower) + ",";
  json += "\"total_bill\":" + String(demoBill);
  json += "}";

  http.PUT(json);
  http.end();

  delay(3000);
}
