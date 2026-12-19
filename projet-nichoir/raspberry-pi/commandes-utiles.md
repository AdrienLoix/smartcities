# Commandes utiles

Remplacer `<utilisateur>` et `<ip-du-pi>` par les valeurs de ton Raspberry Pi.

## Connexion en SSH

Depuis un terminal Windows :

```bash
ssh <utilisateur>@<ip-du-pi>
```

## MQTT

```bash
sudo systemctl start mosquitto                     # démarrer le broker
mosquitto_sub -h localhost -t "testAdriSam" -v     # écouter les messages de test
mosquitto_sub -h localhost -p 1883 -t "#" -v       # écouter tous les messages
```

## Récupérer les photos

```bash
python3 ~/nichoir/mqtt_listener.py                 # lancer le programme d'écoute

# Test : enregistrer une photo reçue dans un fichier
mosquitto_sub -h localhost -t "testAdriSam" -C 1 > photo.jpg

# La copier sur son PC (depuis le PC)
scp <utilisateur>@<ip-du-pi>:/home/<utilisateur>/photo.jpg .
```

Les photos reçues par le script sont dans `~/nichoir/static/images/`.

## MariaDB

```bash
sudo systemctl enable --now mariadb   # démarre le serveur et le relance automatiquement à chaque allumage
sudo systemctl status mariadb         # vérifier que le serveur tourne
```

## Divers

```bash
sudo poweroff    # éteindre le Raspberry Pi
sudo reboot      # le redémarrer
cd ~/nichoir     # dossier du projet
```
