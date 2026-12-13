# SmartCities — Nichoir connecté

Dépôt du projet de **nichoir connecté** réalisé dans le cadre du cours **SmartCities 2026-2027** à la HEPL (Haute École de la Province de Liège), par **Adrien Loix** et **Samuel**.

Il contient aussi les exercices MicroPython du même cours (partie indépendante du projet).

---

## Le projet en bref

L'idée : un nichoir intelligent qui permet de suivre la vie des oiseaux, pour un coût accessible et une grande autonomie.

| Objectif du cahier des charges | Valeur visée |
|---|---|
| Prix | moins de 50 € (les nichoirs connectés du marché coûtent de 130 à 300 €) |
| Autonomie | 6 mois à 1 an sur batterie |
| Évolutivité | panneau solaire possible pour prolonger l'autonomie |

## Comment ça marche

```mermaid
flowchart LR
    PIR["Capteur PIR"] --> CAM["TimerCAM (ESP32)<br/>+ LED infrarouge"]
    CAM -- "Wi-Fi / MQTT" --> RPI["Raspberry Pi<br/>Mosquitto + script Python"]
    RPI --> DB[("Base MariaDB")]
    DB --> WEB["Galerie web (Flask)<br/>à venir"]
```

1. Un **capteur PIR** détecte la présence d'un oiseau dans le nichoir.
2. Le **TimerCAM** prend une photo avec un éclairage infrarouge (au moins 5 minutes entre deux photos).
3. La photo est envoyée en **MQTT** au **Raspberry Pi**, où un script Python l'enregistre avec le niveau de batterie dans une base **MariaDB**.
4. Une **galerie web** (Flask) affichera les images et les données.
5. Pour économiser l'énergie, le système reste en **veille** : il se réveille une fois par jour pour envoyer le niveau de batterie, et à chaque détection de mouvement.

## État d'avancement

| Élément | État |
|---|---|
| Réveil par horloge temps réel (RTC) | ✅ testé |
| Capture et envoi de photos | ✅ testé |
| Schéma électronique (sur breadboard) | ✅ testé (V1 et V2 dans le dépôt, V3 en cours) |
| Principe de fonctionnement de base | ✅ testé |
| Assemblage du code (capture/envoi + gestion du schéma physique) | ⏳ à faire |
| Schéma soudé sur PCB | ⏳ à faire |
| Modèle 3D définitif du nichoir | ⏳ à faire |
| Galerie web Flask | ⏳ prévu |

Le détail jour par jour est dans le **[journal de suivi](projet-nichoir/suivi/journal.md)** et la **[liste des tâches](projet-nichoir/suivi/taches.md)**.

## Structure du dépôt

```
smartcities/
├── projet-nichoir/              ← le projet
│   ├── firmware-esp32/          code du TimerCAM (4 prototypes)
│   ├── raspberry-pi/            réception MQTT, base de données, commandes utiles
│   ├── hardware/                modèle 3D et schémas électroniques (KiCad)
│   └── suivi/                   journal de suivi et liste des tâches
├── cours-micropython/           ← exercices MicroPython (Raspberry Pi Pico W)
├── LICENSE
└── README.md
```

## Matériel

- **TimerCAM** (M5Stack) : ESP32, caméra OV3660 3 Mpx, horloge RTC intégrée, mode veille ultra-basse consommation
- Capteur de présence **PIR SR602** et **LED infrarouge**
- Bascule **CD4013**, transistors **2N7000**, résistances, carte d'essais
- Batterie LiPo 3,7 V 2000 mAh
- **Raspberry Pi** (serveur MQTT, base de données, galerie)

## Pour aller plus loin

- [Détails du projet et du code ESP32](projet-nichoir/README.md)
- [Schéma électronique](projet-nichoir/hardware/schema-electronique/README.md)
- [Mise en place du Raspberry Pi](projet-nichoir/raspberry-pi/README.md)
- [Exercices MicroPython](cours-micropython/README.md)

## Identifiants et mots de passe

Aucun mot de passe n'est stocké dans ce dépôt. Les fichiers `secrets.h` (ESP32) et `config.py` (Raspberry Pi, Pico W) sont à créer localement à partir des fichiers `*.example.*` et sont ignorés par Git.

## Licence

[MIT](LICENSE)
