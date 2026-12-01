--Exercice 1
4. Validation de la fonction de transfert
[bmp_23_001.bmp](https://github.com/user-attachments/files/35695130/bmp_23_001.bmp)
Mesure effectuée pour environ la moitié de la tension d'alimentation de référence (1.65V pour une logique de 3.3V)

Fréquence : Distance entre deux signaux : 1ms
Fréquence calcul : 1/1ms = 1KHz

Rapport cyclique : Quasiment de 50%, mais si on regarde bien, nous pouvons voir qu'il est légèrement inférieur.

5. Analyse des cas limites :
// REFAIRE MESURE MAXIMUM (fichier corrompu)
[bmp_23_002.bmp](https://github.com/user-attachments/files/35695338/bmp_23_002.bmp)

Non, le signal n'est jamais complètement lisse en 0V ou en 3.3V. Cela est du aux parasites de l'ADC qui mesure le potentiomètre.

