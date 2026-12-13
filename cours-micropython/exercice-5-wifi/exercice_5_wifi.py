import machine
import utime
from utime import sleep
import network
import ntptime
from machine import Pin, RTC, PWM
from config import WIFI_SSID, WIFI_PASSWORD  # voir config.example.py

wifi = network.WLAN(network.WLAN.IF_STA)
wifi.active(True)

wifi.connect(WIFI_SSID, WIFI_PASSWORD)

motor_pos = 4000
A = 1999
B = 8100
pas = int((B-A)/60)

pwmM = PWM(Pin(20))
pwmM.freq(50)
pwmM.duty_u16(motor_pos)


while True:
    utime.sleep(1)
    while(wifi.isconnected() != True):
        print("Pas encore")
        utime.sleep(1)
    
    print("Connecté !")
    current_time = RTC().datetime()
    motor_pos = (current_time[6] * pas) + A
    print(f"{current_time[0]}-{current_time[1]:02}-{current_time[2]:02} {current_time[4]:02}:{current_time[5]:02}:{current_time[6]:02}.{current_time[7]:02}")
    print(motor_pos)
    pwmM.duty_u16(motor_pos)
        

