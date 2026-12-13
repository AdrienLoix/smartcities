# Exercice 4 — LED RGB au rythme de la musique

## Objectif

Contrôler une LED RGB avec une Raspberry Pi Pico W : elle change de couleur au rythme de la musique, détecté grâce à un microphone.

## Matériel

Raspberry Pi Pico W, module microphone, module LED RGB (NeoPixel), fils de connexion.

## Branchement

| Broche | Branchement |
|---|---|
| GPIO 18 | LED RGB de type NeoPixel |
| ADC 2 | sortie du microphone |

## Fonctionnement

1. Au démarrage, la LED passe en revue toutes les couleurs de la palette (test).
2. Le signal du microphone est moyenné sur 25 échantillons ; au-dessus d'un seuil, un battement est compté (avec un temps mort de 200 ms pour éviter les doublons).
3. À chaque battement, la LED **change de couleur**.

## Bonus

- Calcul du rythme en **BPM**, affiché toutes les 10 secondes.
- Toutes les 60 secondes, la **moyenne des BPM** est affichée et ajoutée au fichier `logs.txt` sur la carte (fichier ouvert, écrit puis fermé).

Code : [`exercice_4_microphone_led_rgb.py`](exercice_4_microphone_led_rgb.py)
