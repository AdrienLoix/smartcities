# Cours MicroPython — Raspberry Pi Pico W

Exercices réalisés dans le cadre du cours SmartCities. Tous les programmes tournent en **MicroPython** sur une carte **Raspberry Pi Pico W**. Cette partie est indépendante du [projet nichoir](../projet-nichoir/README.md).

## Les exercices

| Exercice | Sujet | Notions |
|---|---|---|
| [1 — GPIO](exercice-1-gpio) | LED et bouton poussoir | entrées/sorties, interruptions, anti-rebond |
| [2 — PWM et ADC](exercice-2-pwm-adc) | Mélodies Mario/Zelda avec volume réglable | PWM, ADC, timer, interruptions |
| [3 — PWM et I2C](exercice-3-pwm-i2c) | Mesures à l'oscilloscope, écran LCD, thermostat | PWM, bus I2C, capteur DHT20 |
| [4 — Microphone et LED RGB](exercice-4-microphone-led-rgb) | Détection de battements (BPM) | ADC, NeoPixel |
| [5 — Wi-Fi](exercice-5-wifi) | Connexion Wi-Fi, heure, servomoteur, modes veille | Wi-Fi, RTC, PWM, sleep |

## Matériel nécessaire

- Une carte **Raspberry Pi Pico W** (v1)
- Un câble Micro-USB (qui gère les données, pas seulement la charge)
- Les composants propres à chaque exercice (indiqués dans chaque README)

## Logiciels requis

- Le firmware **MicroPython** pour Pico W (fichier `.uf2`)
- L'éditeur **Thonny IDE**

## Mise en route

### 1. Flasher la Pico W
1. Récupérer le fichier `.uf2` de MicroPython pour Pico W sur le site officiel.
2. Maintenir le bouton **BOOTSEL** appuyé et brancher la carte en USB.
3. Un lecteur nommé `RPI-RP2` apparaît : y glisser le fichier `.uf2`.
4. La carte redémarre toute seule : MicroPython est prêt.

### 2. Configurer Thonny
1. Ouvrir **Thonny**.
2. `Outils` > `Options` > onglet `Interpréteur`.
3. Choisir **MicroPython (Raspberry Pi Pico)**.
4. Sélectionner le port série de la carte (ou laisser la détection automatique).
5. Valider : la console en bas doit afficher `>>>`.
