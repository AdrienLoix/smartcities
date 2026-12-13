# Exercice 1 — Clignotement de LED avec bouton poussoir

## Objectif

Faire clignoter une LED à différentes vitesses selon le nombre d'appuis sur un bouton poussoir : 0,5 Hz au premier appui, plus vite au deuxième, éteinte au troisième.

## Matériel

Raspberry Pi Pico, une LED, un bouton poussoir, des câbles.

## Branchement

| Broche | Branchement |
|---|---|
| GPIO 16 | une LED en série avec une résistance d'environ 300 Ω (selon la couleur de la LED), vers GND |
| GPIO 18 | un bouton poussoir muni d'une résistance de pull-down |

<img width="842" height="595" alt="Schéma de branchement de l'exercice 1" src="https://github.com/user-attachments/assets/280d8e86-efc8-49c2-bd44-b3e5fef18fd5" />

## Fonctionnement

Chaque appui sur le bouton change la séquence de clignotement de la LED. Le programme gère 6 modes, qui vont par paires :

| Modes | Comportement de la LED |
|---|---|
| 1 et 2 | clignotement lent (1 s allumée, 1 s éteinte, soit 0,5 Hz) |
| 3 et 4 | double flash rapide |
| 5 et 6 | éteinte |

Le bouton déclenche une **interruption** (front montant) avec un **anti-rebond logiciel** de 500 ms.

## Bonus

- Un effet dans le clignotement (double flash).
- Un nombre d'appuis modifié : il faut deux appuis pour passer d'un comportement au suivant.

Code : [`exercice_1_gpio.py`](exercice_1_gpio.py)
