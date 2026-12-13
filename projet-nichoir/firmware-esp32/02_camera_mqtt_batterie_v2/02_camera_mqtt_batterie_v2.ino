#include "secrets.h"  // copier secrets.example.h en secrets.h et le remplir
#include <WiFi.h>
#include <PubSubClient.h>
#include "M5TimerCAM.h"

// 1. Configuration Wi-Fi
const char* ssid = WIFI_SSID;       // défini dans secrets.h
const char* password = WIFI_PASSWORD; // défini dans secrets.h

// 2. Configuration MQTT
const char* mqtt_server = MQTT_SERVER;   // adresse du Raspberry Pi, définie dans secrets.h  // L'adresse du Raspberry Pi

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(115200);

  client.setBufferSize(65535);

  client.setSocketTimeout(30);
  client.setKeepAlive(30);

  TimerCAM.begin();
  TimerCAM.Camera.begin();

  TimerCAM.Camera.sensor->set_pixformat(TimerCAM.Camera.sensor, PIXFORMAT_JPEG);
  TimerCAM.Camera.sensor->set_framesize(TimerCAM.Camera.sensor, FRAMESIZE_VGA);  //FRAMESIZE_QXGA

  TimerCAM.Camera.sensor->set_vflip(TimerCAM.Camera.sensor, 1);
  TimerCAM.Camera.sensor->set_hmirror(TimerCAM.Camera.sensor, 0);

  // Connexion au Wi-Fi
  Serial.print("Connexion à ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(10);
    Serial.print(".");
  }

  Serial.print("\nWiFi connecté. IP de l'ESP32 : ");
  Serial.println(WiFi.localIP());

  //MQTT sur le port par défaut 1883
  client.setServer(mqtt_server, 1883);
}

void reconnect() {
  // Boucle jusqu'à l'établissement de la connexion MQTT
  while (!client.connected()) {
    Serial.print("Tentative de connexion MQTT...");
    // Création d'un ID client unique pour Mosquitto
    String clientId = "ESP32Client-" + String(random(0, 1000));

    if (client.connect(clientId.c_str())) {
      Serial.println("Connecté au broker !");
      //client.publish("testAdriSam", "ESP32 connecté");
    } else {
      Serial.print("Échec, erreur = ");
      Serial.print(client.state());
      Serial.println(" - nouvelle tentative bientôt...");
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // 1. Lecture et envoi du niveau de batterie (en millivolts -> Volts)
  float tensionBatterie = TimerCAM.Power.getBatteryVoltage() / 1000.0;
  String batStr = String(tensionBatterie, 2);
  client.publish("nichoir/batterie", batStr.c_str());
  Serial.printf("Batterie envoyée : %s V\n", batStr.c_str());

  // 2. Capture et envoi de la photo en binaire brut
  Serial.println("Photo !");
  if (TimerCAM.Camera.get()) {
    size_t C = TimerCAM.Camera.fb->len;
    uint8_t* D = TimerCAM.Camera.fb->buf;

    Serial.printf("Taille de l'image : %zu octets\n", C);
    bool succes = client.publish("nichoir/image", D, C);
    if (succes) {
      Serial.println("-> Publication MQTT réussie !");
    } else {
      Serial.println("-> ÉCHEC de la publication MQTT");
    }

    TimerCAM.Camera.free();
  }
  delay(5000);
}
