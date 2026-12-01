--Exercice 1
4. Validation de la fonction de transfert
<img width="800" height="480" alt="bmp_23_001" src="https://github.com/user-attachments/assets/6d616328-2dd1-43fe-bcaf-cd923777b663" />

Mesure effectuée pour environ la moitié de la tension d'alimentation de référence (1.65V pour une logique de 3.3V)

Fréquence : Distance entre deux signaux : 1ms
Fréquence calcul : 1/1ms = 1KHz

Rapport cyclique : Quasiment de 50%, mais si on regarde bien, nous pouvons voir qu'il est légèrement inférieur.

5. Analyse des cas limites :

// REFAIRE MESURE MAXIMUM (fichier corrompu)
<img width="800" height="480" alt="bmp_23_002" src="https://github.com/user-attachments/assets/6fbae428-1f25-4eb9-b81f-ecdad2e6d662" />

Non, le signal n'est jamais complètement lisse en 0V ou en 3.3V. Cela est du aux parasites de l'ADC qui mesure le potentiomètre.


--Exercice 2
2 et 3.

<img width="800" height="480" alt="bmp_25_000" src="https://github.com/user-attachments/assets/7d2069f1-b34d-4b1d-8d46-d1b1492f1b0e" />

Ici, pour estimer la fréquence de transmission, il faut d'abord compter le nombre d'impulsion envoyés au total et sur combien de temps s'étend la transmission complète.

27 impulsions (3 octets) pour une durée totale d'environ 70us

Fréquence = 1/(70us/27) = 385 714Hz = 400KHz Fast Mode

4. Visualiser les ACK
<img width="800" height="480" alt="bmp_25_003" src="https://github.com/user-attachments/assets/03424fd6-6ec0-4120-80f3-acca411c4a6a" />

Adresse de la transmission (les 7 premiers bits envoyés uniquement): 0x3E
Adresse dans la librairie 1602 : 0x3E
L'adresse correspond bien

Nous pouvons directement visualiser les bits ACK. Il s'agit des trois signaux qui ne sont pas exactement à 0V, mais a une tension d'environ 0.3V.

Le ACK est un bit envoyé par l'esclave sur le bus pour confirmer la réception des messages.



