"""Écoute MQTT sur le Raspberry Pi : enregistre les photos et le niveau de batterie dans MariaDB."""
import os
from datetime import datetime
import pymysql
import paho.mqtt.client as mqtt

from config import DB_CONFIG, IMAGE_DIR  # voir config.example.py
derniere_batterie = 0.0

def get_db_connection():
    return pymysql.connect(**DB_CONFIG)

def on_connect(client, userdata, flags, reason_code, properties=None):
    print("Connecté au broker MQTT - En attente de l'ESP32...")
    client.subscribe("nichoir/batterie")
    client.subscribe("nichoir/image")

def on_message(client, userdata, msg):
    global derniere_batterie
    try:
        conn = get_db_connection()
        cur = conn.cursor()

        if msg.topic == "nichoir/batterie":
            derniere_batterie = float(msg.payload.decode("utf-8"))
            cur.execute(
                "INSERT INTO etat_batterie (niveau_batterie) VALUES (%s)",
                (derniere_batterie,)
            )
            print(f"[Batterie] Relevé enregistré : {derniere_batterie} V")

        elif msg.topic == "nichoir/image":
            nom_fichier = f"capture_{datetime.now().strftime('%Y%m%d_%H%M%S')}.jpg"
            chemin_complet = os.path.join(IMAGE_DIR, nom_fichier)
            chemin_relatif = f"images/{nom_fichier}"

            with open(chemin_complet, "wb") as f:
                f.write(msg.payload)

            cur.execute(
                "INSERT INTO captures (chemin_image, niveau_batterie) VALUES (%s, %s)",
                (chemin_relatif, derniere_batterie)
            )
            print(f"[Photo] {nom_fichier} sauvegardée | Batterie : {derniere_batterie} V")

        conn.commit()
        conn.close()
    except Exception as e:
        print(f"Erreur traitement message : {e}")

client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
client.on_connect = on_connect
client.on_message = on_message

client.connect("localhost", 1883, 60)
client.loop_forever()
