from lcd1602 import LCD1602
from machine import I2C, Pin, ADC, Timer, PWM
import utime
from dht20 import DHT20

i2c = I2C(1, scl=Pin(7), sda=Pin(6), freq=100000)
i2c2 = I2C(0, scl=Pin(9), sda=Pin(8), freq=10000)
utime.sleep_ms(300)

d = LCD1602(i2c, 2, 16)
d.display()
d.clear()

dht20 = DHT20(0x38,i2c2)
mesure = dht20.measurements
temp = int(mesure['t'])

adc_mesure = ADC(2)
temp = 0
temp_cons = 0

LedSwitchValue = 0
LedSwitchLimit = 0
PWMLed = PWM(Pin(16))
PWMLed.freq(1000)
PWMLed.duty_u16(0)

PWMSound = PWM(Pin(20))
PWMSound.freq(440)
PWMSound.duty_u16(100)

Pos = 0
timer_adc = Timer()
timer_led = Timer()

def callback_adc(t):
    global temp_cons,temp #permet de sortir la valeur de temp_cons en dehors de l'interruption
    temp_cons_mes = adc_mesure.read_u16()
    temp_cons = int((temp_cons_mes/3276)+15)
    mesure = dht20.measurements
    temp = int(mesure['t'])
    
def callback_led(t):
    global LedSwitchValue
    LedSwitchValue += 1
    if LedSwitchLimit == 0:
        PWMLed.duty_u16(0)
    else:
        if LedSwitchValue < LedSwitchLimit:
        
            if LedSwitchValue <= LedSwitchLimit/2:
                Led_duty = int(65535/(LedSwitchLimit/2)*LedSwitchValue)
                PWMLed.duty_u16(Led_duty)
                
            if LedSwitchValue > LedSwitchLimit/2:
                Led_duty = int(65535/(LedSwitchLimit/2)*((LedSwitchLimit/2)-(LedSwitchValue-(LedSwitchLimit/2))))
                PWMLed.duty_u16(Led_duty)
            
        if LedSwitchValue >= LedSwitchLimit:
            LedSwitchValue = 0
        
    
    
timer_adc.init(freq=1, mode=Timer.PERIODIC, callback=callback_adc)
timer_led.init(freq=100, mode=Timer.PERIODIC, callback=callback_led)

while True:
    utime.sleep(0.5)
    print(f"Set : {temp_cons}")
    print(f"Ambient : {temp}")
    utime.sleep_ms(100)
    d.setCursor(0, 0)
    d.print(f"Set :{temp_cons}")
    d.setCursor(7, 0)
    d.print("||")
    d.setCursor(9, 0)
    d.print(f"Amb :{temp}")
    
    d.setCursor(0, 1)
    #Le premier fait défiler le mot Alarm, le deuxième le fait clignoter.
    if temp > temp_cons + 3:
        if Pos == 8:
            Pos = 0
            d.setCursor(0, 1)
            d.print("                ")
        d.setCursor(Pos, 1)
        d.print(" ALARM !")
        Pos += 1
    else:
        d.print("                ")
        Pos = 0
    
    
    """if temp > temp_cons + 3:
        if Pos >= 0 and Pos < 1:
            d.print("ALARM !")
        
        if Pos >= 1 and Pos < 2:
            d.print("                ")
            
        Pos += 1
        
        if Pos >= 2:
            Pos = 0
        
    else:
        d.print("                ")
        Pos = 0
    """
        
    if temp >= temp_cons and temp < temp_cons + 3:
        LedSwitchLimit = 200
        PWMSound.duty_u16(0)
            
    elif temp > temp_cons + 3:
        LedSwitchLimit = 50
        PWMSound.freq(440)
        PWMSound.duty_u16(100)
            
    else:
        LedSwitchLimit = 0
        PWMSound.duty_u16(0)
        
        
    
