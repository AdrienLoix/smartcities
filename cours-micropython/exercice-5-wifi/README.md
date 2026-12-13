# Exercice 5 — Horloge connectée et profilage énergétique

## Objectif

Réaliser une horloge avec une Raspberry Pi Pico W et un servomoteur : l'heure est récupérée sur internet et l'angle du servo indique la position de l'aiguille. On analyse aussi le schéma de la carte pour l'alimenter avec un **Power Profiler Kit 2 (PPK2)** et mesurer sa consommation dans différents modes.

## Matériel

Raspberry Pi Pico W, servomoteur, PPK2 et ses câbles de mesure, fils de connexion.

## Le programme

[`exercice_5_wifi.py`](exercice_5_wifi.py) :

1. connecte la Pico W au réseau Wi-Fi ;
2. lit l'heure courante ;
3. positionne le **servomoteur** (PWM à 50 Hz, GPIO 20) selon la seconde en cours (60 positions).

### Configuration du Wi-Fi

Les identifiants ne sont pas stockés dans le dépôt.

1. Copier `config.example.py` en **`config.py`** et remplir le nom et le mot de passe du réseau.
2. Enregistrer `config.py` sur la carte avec Thonny, à côté du programme.

## Profilage énergétique (PPK2)

L'énoncé demande de relever la consommation moyenne dans quatre états.

**État 1 — Actif, Wi-Fi allumé (recherche du réseau)**

<img width="1595" height="709" alt="État 1 : recherche wifi" src="https://github.com/user-attachments/assets/92ffb2cf-b989-4593-8e8c-4e2079c1e43c" />

**État 2 — Actif, Wi-Fi éteint**

<img width="1595" height="709" alt="État 2 : wifi off" src="https://github.com/user-attachments/assets/15b19524-907c-402d-a842-a9d620ee9b71" />

**État 3 — Light sleep** (`machine.lightsleep()`)

<img width="1582" height="703" alt="État 3 : light sleep" src="https://github.com/user-attachments/assets/a2a139f5-2830-48b6-a97c-ada62df9d63d" />

**État 4 — Deep sleep** (`machine.deepsleep()`)

<img width="1582" height="701" alt="État 4 : deep sleep" src="https://github.com/user-attachments/assets/03434942-cd55-49fe-88f1-b16ee9914d69" />

> **À compléter (demandé dans l'énoncé)** :
> - la consommation moyenne relevée pour chaque état ;
> - le commentaire sur l'impact énergétique du maintien de la connexion réseau ;
> - l'analyse du schéma de la Pico W : broche où brancher la sortie positive du PPK2 (VSYS, VBUS, régulateur 3V3), justification et tension configurée ;
> - le code qui fait passer la carte par les quatre états.
