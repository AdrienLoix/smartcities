# Exercice 2 — Volume d'une mélodie

## Objectif

Jouer une mélodie en boucle sur un buzzer, dont le volume est réglé en direct par un potentiomètre.

## Matériel

Raspberry Pi Pico, un potentiomètre, un buzzer, des câbles (plus un bouton et une LED pour les bonus).

## Branchement

| Broche | Branchement |
|---|---|
| GPIO 16 | un bouton poussoir muni d'une résistance de pull-down |
| GPIO 18 | une LED en série avec une résistance d'environ 300 Ω (selon la couleur), vers GND |
| GPIO 27 | un buzzer passif vers GND (génère le son) |
| GPIO 28 (ADC 2) | la broche curseur d'un potentiomètre (les deux autres broches vont au 3,3 V et au GND) |

## Fonctionnement

- **Mélodie** : deux mélodies sont programmées (thèmes de **Mario** et de **Zelda**), jouées note par note en boucle.
- **Volume en temps réel** : un timer matériel s'exécute 100 fois par seconde, lit la valeur du potentiomètre et l'applique au rapport cyclique (`duty_u16`) du signal PWM du buzzer.

## Bonus

- **Changement de mélodie** : une pression sur le bouton bascule entre Mario et Zelda (interruption sur front montant, anti-rebond logiciel de 500 ms).
- **LED au rythme de la mélodie** : elle s'allume pendant chaque note et s'éteint pendant les silences.

Code : [`exercice_2_pwm_adc.py`](exercice_2_pwm_adc.py)
