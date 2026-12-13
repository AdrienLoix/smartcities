#include "secrets.h"  // copier secrets.example.h en secrets.h et le remplir
#include <WiFi.h>
#include <PubSubClient.h>
#include "M5TimerCAM.h"
#include <time.h>

// 1. Configuration Wi-Fi
const char* ssid = WIFI_SSID;       // défini dans secrets.h
const char* password = WIFI_PASSWORD; // défini dans secrets.h

WiFiClient espClient;
PubSubClient client(espClient);

struct tm t;
int IRS_sw=0; //0 = ? 1 = ?
int heure = 0, minute = 0, seconde = 0;

void WifiConnect() {
  client.setSocketTimeout(30);
  client.setKeepAlive(30);

  // Connexion au Wi-Fi
  Serial.print("Connexion à ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1);
  }

  Serial.print("\nWiFi connecté. IP de l'ESP32 : ");
  Serial.println(WiFi.localIP());
  TimerCAM.Power.setLed(255);
}

void setup() {
  TimerCAM.begin(true);
  bool RTC_wakeUp = TimerCAM.Rtc.getIRQstatus();
  TimerCAM.Rtc.clearIRQ();

  TimerCAM.Power.setLed(10);
  Serial.begin(115200);

  if (TimerCAM.Rtc.getVoltLow()) {  //Configuration du RTC si pas configuré

      TimerCAM.Power.setLed(100);
      Serial.println("Configuration du RTC");

      configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pool.ntp.org");

      if (getLocalTime(&t)) {
        heure = t.tm_hour;
        minute = t.tm_min;
        seconde = t.tm_sec;
        TimerCAM.Rtc.setDateTime(&t);
      }
      Serial.printf("%dh%dm%ds\n", heure, minute, seconde);
    }  //*/

  
  if (RTC_wakeUp) {
    if(WiFi.status() != WL_CONNECTED) WifiConnect();

    rtc_time_t RTC = TimerCAM.Rtc.getTime();  //Lecture du RTC
    Serial.printf("RTC %dh%dm%ds\n", RTC.hours, RTC.minutes, RTC.seconds);

    delay(200);

    TimerCAM.Power.setLed(0);
    TimerCAM.Power.powerOff();
  } else {
    
  }
}

void loop() {
  client.setBufferSize(65535);

  /* rtc_time_t RTC = TimerCAM.Rtc.getTime();
  Serial.printf("RTC %dh%dm%ds\n", RTC.hours, RTC.minutes, RTC.seconds);

  delay(1000);*/
}
