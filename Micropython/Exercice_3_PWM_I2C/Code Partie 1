import machine
import utime
from utime import sleep
from machine import Pin, RTC, PWM, ADC, Timer

Valeur = ADC(2)
pwmM = PWM(Pin(15))
timer_adc = Timer()
Mesure = 10000

while True:
    pwmM.freq(1000)
    A = 0
    B = 65536
    C = 32000
    Mesure = Valeur.read_u16()
    pwmM.duty_u16(Mesure)
    print(Mesure)
    utime.sleep_ms(10)
        


