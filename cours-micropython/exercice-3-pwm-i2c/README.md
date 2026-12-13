# Exercice 3 — PWM, bus I2C et thermostat

Cet exercice regroupe un **laboratoire** d'analyse de signaux au PicoScope (parties 1 et 2) et un **thermostat** (partie 3).

| Partie | Code | Sujet |
|---|---|---|
| 1 | [`partie_1_pwm_adc.py`](partie_1_pwm_adc.py) | un signal PWM dont le rapport cyclique suit la valeur lue sur l'ADC |
| 2 | [`partie_2_lcd_i2c.py`](partie_2_lcd_i2c.py) | affichage sur un écran LCD1602 via le bus I2C |
| 3 | [`partie_3_thermostat.py`](partie_3_thermostat.py) | thermostat avec capteur DHT20, écran LCD, LED et buzzer |

**Objectifs du laboratoire** : mettre en œuvre ADC, PWM et I2C en MicroPython ; utiliser un oscilloscope numérique (PicoScope) pour caractériser des signaux ; établir la fonction de transfert ADC → PWM ; analyser et décoder le protocole I2C.

---

## Partie 1 — Signal PWM commandé par un potentiomètre

Un potentiomètre (entrée ADC) commande le rapport cyclique d'un signal PWM sur le GPIO 15 (1 kHz). Sur le PicoScope : canal A sur le signal PWM, canal B sur le curseur du potentiomètre, masses communes.

### Validation de la fonction de transfert

<img width="800" height="480" alt="Mesure PWM à mi-tension" src="https://github.com/user-attachments/assets/6d616328-2dd1-43fe-bcaf-cd923777b663" />

Mesure effectuée pour environ la moitié de la tension d'alimentation de référence (1,65 V pour une logique de 3,3 V).

- **Fréquence** : distance entre deux signaux de 1 ms, donc 1 / 1 ms = **1 kHz**.
- **Rapport cyclique** : quasiment de 50 %, mais, en regardant bien, légèrement inférieur.

### Analyse des cas limites

> **À refaire** : mesure du maximum (le fichier était corrompu).

<img width="800" height="480" alt="Mesure PWM, cas limite" src="https://github.com/user-attachments/assets/6fbae428-1f25-4eb9-b81f-ecdad2e6d662" />

Le signal n'est jamais complètement lisse à 0 V ou à 3,3 V. Cela est dû aux parasites de l'ADC qui mesure le potentiomètre.

> **À compléter (demandé dans l'énoncé)** : la justification mathématique de l'opération réalisée par le microcontrôleur pour le rapport cyclique de 50 %, et une capture pour chacune des deux butées (0 V et 3,3 V).

---

## Partie 2 — Décodage du bus I2C (écran LCD1602)

Le microcontrôleur (maître) dialogue avec l'écran LCD1602 (esclave). Sur le PicoScope : canal A sur SCL (horloge), canal B sur SDA (données).

### Fréquence de transmission

<img width="800" height="480" alt="Trame I2C" src="https://github.com/user-attachments/assets/7d2069f1-b34d-4b1d-8d46-d1b1492f1b0e" />

Pour estimer la fréquence de transmission, on compte le nombre d'impulsions envoyées au total et la durée de la transmission complète.

- 27 impulsions (3 octets) pour une durée totale d'environ 70 µs
- Fréquence = 1 / (70 µs / 27) ≈ 385 714 Hz ≈ **400 kHz (Fast Mode)**

### Adresse et bits ACK

<img width="800" height="480" alt="Bits ACK sur le bus I2C" src="https://github.com/user-attachments/assets/03424fd6-6ec0-4120-80f3-acca411c4a6a" />

- Adresse de la transmission (7 premiers bits) : `0x3E`.
- Adresse dans la bibliothèque LCD1602 : `0x3E`. Les deux correspondent.
- Les bits **ACK** se voient directement : ce sont les trois signaux qui ne sont pas exactement à 0 V, mais à environ 0,3 V.
- Le ACK est un bit envoyé par l'esclave sur le bus pour confirmer la réception des messages.

> **À compléter (demandé dans l'énoncé)** : la capture de la condition de Start (front descendant de SDA pendant que SCL est haut) et son explication.

---

## Partie 3 — Thermostat

### Objectif

Gérer un thermostat à plusieurs états : le potentiomètre règle la température de consigne, le capteur mesure la température ambiante, et le système réagit selon l'écart.

### Matériel

Raspberry Pi Pico W, capteur de température/humidité **DHT20** (I2C), potentiomètre, écran **LCD1602** (I2C), LED, buzzer, câbles.

### Fonctionnement

- Le potentiomètre (ADC) donne la **consigne**, de 15 °C à environ 35 °C.
- La température est lue sur le DHT20 toutes les secondes.
- L'écran affiche la consigne (`Set`) et la température ambiante (`Amb`).

| Situation | LED (GPIO 16) | Buzzer (GPIO 20) | Écran |
|---|---|---|---|
| Température inférieure à la consigne | éteinte | silencieux | — |
| Entre la consigne et la consigne + 3 °C | bat à 0,5 Hz | silencieux | — |
| Plus de 3 °C au-dessus de la consigne | bat plus vite (2 Hz) | sonne (440 Hz) | message **ALARM !** |

### Bonus

- **Battement progressif** de la LED (variation continue de la luminosité en PWM).
- Le mot **ALARM** défile sur l'écran.

> **À compléter** : schéma de branchement et photo ou vidéo du résultat.
