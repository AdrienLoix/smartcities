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


--Exercice 2
2 et 3.
[bmp_25_000.bmp](https://github.com/user-attachments/files/35695548/bmp_25_000.bmp)

Ici, pour estimer la fréquence de transmission, il faut d'abord compter le nombre d'impulsion envoyés au total et sur combien de temps s'étend la transmission complète.

27 impulsions (3 octets) pour une durée totale d'environ 70us

Fréquence = 1/(70us/27) = 385 714Hz = 400KHz Fast Mode

4. Visualiser les ACK
[bmp_25_003.bmp](https://github.com/user-attachments/files/35695769/bmp_25_003.bmp)

Voici une autre mesure effectué, nous pouvons visualiser les bits ACK. Il s'agit des trois signaux qui ne sont pas exactement à 0V, mais a une tension d'environ 0.3V.

Le ACK est un bit envoyé par l'esclave sur le bus pour confirmer la réception des messages.



