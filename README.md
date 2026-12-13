# Arduino

Small Arduino and ESP8266 projects with sensors, displays, radio and MQTT. I started this repository in 2015 and reviewed it in December 2026.

*Proyectos pequeños con Arduino y ESP8266: sensores, pantallas, radio y MQTT. Empecé este repositorio en 2015 y lo revisé en diciembre de 2026.*

![Boiler controller with its LCD](ESP8266/caldera/main.jpg)

## Projects / Proyectos

| Project | Board | What it does | Qué hace |
| --- | --- | --- | --- |
| [Boiler / Caldera](ESP8266/caldera) | NodeMCU v3 (ESP8266) | Measures flow and return temperatures, shows them on an LCD and switches the pump by MQTT | Mide la ida y el retorno, los muestra en un LCD y controla la bomba por MQTT |
| [DHT22 + LCD](DHT22_LCDi2c) | Arduino Nano | Temperature and humidity on a 20x4 LCD | Temperatura y humedad en un LCD 20x4 |
| [Distance + LCD](DistanceLCD) | Arduino Nano | Distance with an HC-SR04 on a 20x4 LCD | Distancia con un HC-SR04 en un LCD 20x4 |
| [DHT22 + DS18B20](DHT22AndDS18B20) | Arduino + ENC28J60 | Small web page with the readings of both sensors | Página web con las lecturas de los dos sensores |
| [433 MHz link](Transmitter433Mhz) | Nano (sender), UNO (receiver) | Sends a temperature by radio and shows it on an LCD | Envía una temperatura por radio y la muestra en un LCD |
| [LM35](LM35) | Arduino Nano | Temperature by serial port | Temperatura por el puerto serie |
| [ACS712](acs712/currentMeter) | Arduino | Current by serial port | Corriente por el puerto serie |

## Libraries / Librerías

Install them from the Arduino IDE library manager:

- **Boiler:** OneWire, DallasTemperature, PubSubClient, LiquidCrystal_I2C (Frank de Brabander)
- **DHT22:** DHT sensor library (Adafruit)
- **LCD projects:** LiquidCrystal_I2C (Frank de Brabander)
- **433 MHz:** VirtualWire, OneWire, DallasTemperature
- **Web page:** UIPEthernet, OneWire, DHT sensor library

## Before you publish your own version / Antes de publicar tu versión

Keep Wi-Fi and MQTT credentials out of the repository, and remove the location from your photos.

*No subas las claves de la wifi ni de MQTT, y quita la ubicación de las fotos.*
