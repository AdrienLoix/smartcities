# Schéma électronique

Circuit de **réveil et d'alimentation** du nichoir : le capteur de présence (PIR) déclenche l'alimentation de l'ESP32 (TimerCAM) et de la LED flash ; le reste du temps, l'ESP32 n'est pas alimenté, ce qui économise la batterie.

Les schémas sont dessinés avec **KiCad 9** (fichiers `.kicad_sch`, ouvrables avec l'éditeur de schéma de KiCad). Une image `.png` est fournie pour chaque version.

| Version | État | Fichiers |
|---|---|---|
| **V1** | testée sur breadboard, défauts identifiés | [`v1/`](v1) |
| **V2** | version modifiée | [`v2/`](v2) |
| **V3** | en cours, pour gagner en stabilité et en fiabilité | à venir |

---

## Les blocs du circuit (V2)

![Schéma V2](v2/schema_v2.png)

| Bloc | Rôle (d'après le schéma) |
|---|---|
| **PIR SR-602** (`J5`) | Capteur de présence : sa sortie est reliée à l'entrée d'horloge de la bascule A. |
| **Bascule A** (`U2A`, CD4013) | Mémorise la détection. Sa sortie `Q̄` commande le transistor ; sa sortie `Q` alimente la LED flash et est lue par la bascule B. |
| **Transistor** `Q2` (BC328, PNP) | Interrupteur côté positif : relie VCC à l'alimentation de l'ESP32 (`J7`, broche 1). La résistance `R5` (1 kΩ) limite le courant de base. |
| **LED flash** (`D2` + `R6` 100 Ω) | Éclairage, branché sur la sortie `Q` de la bascule A. |
| **Bascule B** (`U2B`, CD4013) | Son horloge est reliée à une sortie de l'ESP32 (`J7`, broche 4) ; sa sortie `Q` est reliée à l'entrée de remise à zéro (`R`) de la bascule A. Elle bloque la bascule A après une photo (voir ci-dessous). |
| **Rappel à la masse** `R7` (10 kΩ) | Maintient l'horloge de la bascule B à 0 quand l'ESP32 n'est pas alimenté. |
| **Remise à zéro à la mise sous tension** (`C6` 100 nF + `R4` 10 kΩ) | Sur l'entrée `R` de la bascule B. |
| **Alimentation du CD4013** (`U2C`, `C4` 100 nF, `C5` 10 µF) | Alimentation et découplage du circuit intégré. |
| **Connecteurs** | `J6` batterie, `J8` vers la batterie de l'ESP32, `J7` vers l'ESP32 (alimentation, masse, signal). |

> Cette description a été faite en lisant le schéma : à relire et corriger par l'équipe.

### Verrouillage de 5 minutes

Une fois la photo prise, la bascule B **bloque la bascule A** : le capteur PIR ne peut pas relancer l'ESP32 pendant 5 minutes, ce qui évite d'enchaîner les réveils. Au bout de ces 5 minutes, l'ESP32 se réveille grâce à son horloge RTC et remet la bascule à zéro avant de se rendormir.

---

## V1 : défauts identifiés

![Schéma V1](v1/schema_v1.png)

Après test, trois défauts ont été relevés :

1. **LED flash toujours allumée** : elle s'allume tant que l'ESP32 est alimenté, car elle est placée au mauvais endroit. Elle devrait être placée sur la sortie `Q` pour ne s'activer que lors de la photo.
2. **Horloge de la bascule B instable** : lorsque l'ESP32 n'est pas alimenté, son GPIO est à l'état flottant, donc l'entrée d'horloge flotte aussi.
3. **Résistance de base du transistor trop grande** : lors d'un appel de courant, elle provoque une chute de tension et un redémarrage de l'ESP32 par *brownout*.

## V2 : ce qui change par rapport à la V1

Différences visibles entre les deux schémas :

| | V1 | V2 |
|---|---|---|
| LED flash | sur l'alimentation de l'ESP32 (collecteur du transistor), via `R3` 100 Ω | sur la sortie `Q` de la bascule A, via `R6` 100 Ω |
| Résistance de base du transistor | 2 kΩ (`R2`) | 1 kΩ (`R5`) |
| Horloge de la bascule B | reliée à l'ESP32, sans résistance | avec une résistance de rappel à la masse de 10 kΩ (`R7`) |

## V3

Une troisième version est en cours d'étude, pour obtenir un circuit plus stable et plus fiable.
