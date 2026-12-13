# HC-SR04 distance sensor with an I2C LCD

In this project you will learn how to connect an HC-SR04 ultrasonic sensor and a 20x4 I2C LCD to an Arduino Nano.

## Libraries

- LiquidCrystal_I2C (Frank de Brabander)

## Connections

| Part | Pin | Arduino |
| --- | --- | --- |
| LCD | SDA | A4 |
| LCD | SCL | A5 |
| HC-SR04 | Trig | D8 |
| HC-SR04 | Echo | D7 |

## LCD address

This display uses the address `0x27`. If yours is different, find it with an I2C scanner sketch and change this line:

```cpp
LiquidCrystal_I2C lcd(0x27, 20, 4);
```

Upload the sketch and the distance in centimetres will appear on the LCD.

![Distance on the LCD](IMG_0747.JPG)

![Wiring of the HC-SR04 and the Arduino Nano](IMG_0749.JPG)
