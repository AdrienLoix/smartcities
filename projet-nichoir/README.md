# Projet nichoir connecté

Vue d'ensemble du projet : voir le [README principal](../README.md).

## Contenu

| Dossier | Contenu |
|---|---|
| [`firmware-esp32/`](firmware-esp32) | Programmes du TimerCAM (Arduino) |
| [`raspberry-pi/`](raspberry-pi) | Script de réception MQTT → MariaDB, commandes utiles |
| [`hardware/`](hardware) | Modèle 3D du nichoir, [schémas électroniques](hardware/schema-electronique/README.md) (KiCad) |
| [`suivi/`](suivi) | Journal de suivi et liste des tâches |

## Les prototypes ESP32

Chaque dossier est un « sketch » Arduino indépendant. Ils sont numérotés dans l'ordre de leur création.

| Prototype | Ce qu'il fait |
|---|---|
| `01_camera_mqtt_v1` | Prend une photo JPEG (VGA) toutes les 5 s et l'envoie en MQTT sur le sujet `testAdriSam`. |
| `02_camera_mqtt_batterie_v2` | Même principe, avec en plus l'envoi de la tension de la batterie (sujet `nichoir/batterie`) ; la photo part sur `nichoir/image`. |
| `03_rtc_test_v1` | Test de l'horloge RTC : mise à l'heure par internet (NTP, fuseau Europe/Bruxelles) si besoin, réveil par le RTC, lecture de l'heure, puis extinction. |
| `04_rtc_test_v2` | Test du RTC avec messages MQTT de contrôle et programmation d'une alarme de réveil (valeur de test de 5 s, 300 s prévues). Pilote aussi les broches GPIO 33 et 13. |

> Le code qui **combine** la détection de présence, la capture/envoi de la photo et la gestion de l'alimentation n'est pas encore assemblé (voir [tâches](suivi/taches.md)).

## Utiliser le code ESP32

1. Installer l'**Arduino IDE** et la bibliothèque du TimerCAM : [m5stack/TimerCam-arduino](https://github.com/m5stack/TimerCam-arduino), ainsi que **PubSubClient**.
2. Ouvrir un dossier de `firmware-esp32/` (par exemple `02_camera_mqtt_batterie_v2`).
3. Copier `secrets.example.h` en **`secrets.h`** dans ce même dossier, puis y mettre le nom et le mot de passe du Wi-Fi, ainsi que l'adresse IP du Raspberry Pi.
4. Brancher le TimerCAM (attention aux polarités) et téléverser.

## Raspberry Pi

La réception des photos et la base de données sont décrites dans [`raspberry-pi/README.md`](raspberry-pi/README.md).
