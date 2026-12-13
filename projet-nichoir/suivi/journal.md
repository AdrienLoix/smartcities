# Journal de suivi

Ce journal retrace l'avancement du projet, du plus récent au plus ancien. Il a été reconstitué à partir de l'historique Git et des informations de l'équipe, et se complète au fil du projet.

## 13/12/2026 — Mise en ordre du dépôt
- Réorganisation du dépôt (dossiers, noms de fichiers, README).
- Retrait des mots de passe du code : ils passent dans des fichiers locaux ignorés par Git.
- Ajout des schémas électroniques **V1** et **V2** (KiCad) avec l'analyse des défauts de la V1.
- Schéma **V3** en cours, pour un circuit plus stable et plus fiable.
- Ajout des consignes des exercices MicroPython dans les README du cours.

## 11/12/2026 — Alimentation + RTC fonctionnent ensemble
- Confirmation du fonctionnement du montage de **gestion d'alimentation** associé au **RTC**.
- Ajout du prototype `04_rtc_test_v2` (RTC + messages MQTT de contrôle).

## 08/12/2026 — Premier test du RTC dans le dépôt
- Ajout du prototype `03_rtc_test_v1` (mise à l'heure NTP, réveil par RTC, extinction).
- Ajout du premier modèle 3D du nichoir (`First_Model.FCStd`).

## 07/12/2026 — Test du RTC
- Test du RTC, apprentissage de son fonctionnement.
- Adaptation du schéma électronique en conséquence (voir [schémas](../hardware/schema-electronique/README.md)).

## 04/12/2026 — Schéma original
- Réalisation du schéma électronique original (V1).

## 30/11/2026 — Chaîne de réception sur le Raspberry Pi
- Script Python d'écoute MQTT qui enregistre les photos et le niveau de batterie dans MariaDB.
- Prototype `02_camera_mqtt_batterie_v2` : envoi de la tension de la batterie en plus de la photo.
- Mise au point des commandes SSH, MQTT et MariaDB.

## 20/11/2026 — Messages Wi-Fi et MQTT
- Amélioration des messages de connexion du prototype `01_camera_mqtt_v1`.

## 16/11/2026 — Premier code ESP32
- Première version du code TimerCAM → MQTT (`01_camera_mqtt_v1`) : photo envoyée au Raspberry Pi.

---

## Modèle pour une nouvelle entrée

```markdown
## JJ/MM/AAAA — Titre court
- Ce qui a été fait
- Ce qui a été testé et le résultat (mesures, constats)
- Problèmes rencontrés et corrections apportées
```
