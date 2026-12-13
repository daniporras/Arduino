# DHT22 with an I2C LCD

In this project you will learn how to connect a DHT22 sensor and a 20x4 I2C LCD to an Arduino Nano.

## Libraries

- DHT sensor library (Adafruit)
- LiquidCrystal_I2C (Frank de Brabander)

## Connections

| Part | Pin | Arduino |
| --- | --- | --- |
| LCD | SDA | A4 |
| LCD | SCL | A5 |
| DHT22 | Data | D5 |

## LCD address

This display uses the address `0x27`. If yours is different, find it with an I2C scanner sketch and change this line:

```cpp
LiquidCrystal_I2C lcd(0x27, 20, 4);
```

Upload the sketch and the temperature and humidity will appear on the LCD.

![Temperature and humidity on the LCD](IMG_0746.JPG)
