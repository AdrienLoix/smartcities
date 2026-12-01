from lcd1602 import LCD1602
from machine import I2C, Pin
import utime

i2c = I2C(1, scl=Pin(7), sda=Pin(6), freq=260000)
d = LCD1602(i2c, 2, 16)
d.display()
d.clear()

while True:
    utime.sleep_us(100000)
    #d.setCursor(0, 0)
    #d.print("Adrien Loix")
    d.print("A")

    #d.setCursor(0, 1)
    #d.print("Passerelle")
    #utime.sleep_ms(10)
