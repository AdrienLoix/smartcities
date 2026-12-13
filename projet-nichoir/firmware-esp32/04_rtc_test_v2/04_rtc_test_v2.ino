#include "secrets.h"  // copier secrets.example.h en secrets.h et le remplir
#include <WiFi.h>
#include <PubSubClient.h>
#include "M5TimerCAM.h"
#include <time.h>

// 1. Configuration Wi-Fi
const char* ssid = WIFI_SSID;       // défini dans secrets.h
const char* password = WIFI_PASSWORD; // défini dans secrets.h

// 2. Configuration MQTT
const char* mqtt_server = MQTT_SERVER;   // adresse du Raspberry Pi, définie dans secrets.h  // L'adresse de ton Raspberry Pi 

WiFiClient espClient;
PubSubClient client(espClient);

struct tm t;
int IRS_sw = 0;  //0 = ? 1 = ?
int heure = 0, minute = 0, seconde = 0;

void WifiConnect() {
  if (WiFi.status() != WL_CONNECTED) {
    client.setSocketTimeout(30);
    client.setKeepAlive(30);

    // Connexion au Wi-Fi
    Serial.print("Connexion à ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
      delay(1);
    }

    client.setServer(mqtt_server, 1883);

    if (client.connect("TimerCam_Client")) {
      client.publish("testAdriSam", "ESP32 connecté !");
    }

    Serial.print("\nWiFi connecté. IP de l'ESP32 : ");
    Serial.println(WiFi.localIP());
    TimerCAM.Power.setLed(255);
  }
}

void setup() {
  TimerCAM.begin(true);
  bool RTC_wakeUp = TimerCAM.Rtc.getIRQstatus();
  TimerCAM.Rtc.clearIRQ();

  int a = 33;
  pinMode(a, OUTPUT);
  digitalWrite(a, HIGH);

  TimerCAM.Power.setLed(10);
  Serial.begin(115200);

  if (TimerCAM.Rtc.getVoltLow()) {  //Configuration du RTC si pas configuré
    WifiConnect();
    TimerCAM.Power.setLed(100);
    Serial.println("Configuration du RTC...");
    client.publish("testAdriSam", "Configuration du RTC...");

    configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pool.ntp.org");

    if (getLocalTime(&t)) {
      heure = t.tm_hour;
      minute = t.tm_min;
      seconde = t.tm_sec;
      TimerCAM.Rtc.setDateTime(&t);
    }

    char rtcMsg[32];
    rtc_time_t RTC = TimerCAM.Rtc.getTime();
    snprintf(rtcMsg, sizeof(rtcMsg), "RTC %dh%dm%ds", RTC.hours, RTC.minutes, RTC.seconds);
    client.publish("testAdriSam", rtcMsg);

    Serial.printf("%dh%dm%ds\n", heure, minute, seconde);
  } else {
    if (getLocalTime(&t)) {
      heure = t.tm_hour;
      minute = t.tm_min;
      seconde = t.tm_sec;
      TimerCAM.Rtc.setDateTime(&t);
    }
  }  //*/

  int WakeUpHour = 15;
  int WakeUpMin = 12;
  TimerCAM.Rtc.setAlarmIRQ(WakeUpHour, WakeUpMin);

  if (RTC_wakeUp) {

    WifiConnect();
    client.publish("testAdriSam", "RTC wakeup");
    client.loop();
    espClient.flush();
    delay(150);

    TimerCAM.Power.setLed(100);
    rtc_time_t RTC = TimerCAM.Rtc.getTime();  //Lecture du RTC
    Serial.printf("RTC %dh%dm%ds\n", RTC.hours, RTC.minutes, RTC.seconds);

    int b = 13;
    pinMode(b, OUTPUT);
    digitalWrite(b, HIGH);
    delay(50);
    TimerCAM.Power.setLed(0);
    TimerCAM.Power.powerOff();

  } else {
    int b = 13;
    pinMode(b, OUTPUT);
    digitalWrite(b, HIGH);

    WifiConnect();
    TimerCAM.Rtc.setAlarmIRQ(5);  //300
    client.publish("testAdriSam", "PYR");

    char rtcMsg[32];
    rtc_time_t RTC = TimerCAM.Rtc.getTime();
    snprintf(rtcMsg, sizeof(rtcMsg), "RTC %dh%dm%ds", RTC.hours, RTC.minutes, RTC.seconds);
    client.publish("testAdriSam", rtcMsg);

    delay(200);
    TimerCAM.Power.setLed(0);
    TimerCAM.Power.powerOff();
  }
}

void loop() {
  //client.setBufferSize(65535);
  //delay(1000);
}
