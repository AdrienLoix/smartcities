# Raspberry Pi : réception des photos et base de données

Le Raspberry Pi joue trois rôles :

1. **Broker MQTT** (Mosquitto) : reçoit les messages de l'ESP32.
2. **Script d'écoute** (`mqtt_listener.py`) : enregistre chaque photo dans un fichier et dans la base de données.
3. **Galerie web** (Flask) : à venir.

## Sujets MQTT utilisés

| Sujet | Contenu |
|---|---|
| `nichoir/batterie` | tension de la batterie, en volts |
| `nichoir/image` | photo JPEG (données brutes) |

## Installation

Prérequis : Mosquitto, MariaDB, Python 3 avec `paho-mqtt` et `pymysql`.

```bash
sudo systemctl enable --now mosquitto
sudo systemctl enable --now mariadb
pip install paho-mqtt pymysql
```

Copier `config.example.py` en **`config.py`** et y renseigner le mot de passe de la base et le dossier des images. Ce fichier est ignoré par Git.

## Lancer l'écoute

```bash
python3 mqtt_listener.py
```

- Chaque photo reçue est enregistrée sous le nom `capture_AAAAMMJJ_HHMMSS.jpg`.
- Elle est associée dans la base au dernier niveau de batterie reçu.

## Base de données

Base `nichoir_db`, avec deux tables utilisées par le script :

| Table | Colonnes utilisées |
|---|---|
| `etat_batterie` | `niveau_batterie` |
| `captures` | `chemin_image`, `niveau_batterie` |

> Le script de création des tables n'est pas encore dans le dépôt.

## Commandes utiles

Voir [`commandes-utiles.md`](commandes-utiles.md) (connexion SSH, MQTT, MariaDB, arrêt du Pi).
