# Boiler controller / Control de la caldera

An ESP8266 that measures the flow and return temperatures of a heating circuit, shows them on a 20x4 LCD, publishes them by MQTT and switches the circulation pump from a phone.

*Un ESP8266 que mide la temperatura de ida y de retorno de la calefacción, la muestra en un LCD 20x4, la publica por MQTT y permite encender o apagar la bomba desde el móvil.*

![General view of the installation](installation.jpg)

![LCD with the time and both temperatures](main.jpg)

## Hardware

| Part | Connection |
| --- | --- |
| Two DS18B20 probes | D3 (same wire) |
| 20x4 I2C LCD, address `0x27` | SDA and SCL |
| Pump relay, active LOW | GPIO2 (D4) |

The pump starts **on** when the board boots. Change `PUMP_ON_AT_BOOT` if you need the opposite.

> This is a hobby project. It does not replace the safety devices of a boiler.

## Setup / Puesta en marcha

1. Copy `config.example.h` to `config.h` and fill in your Wi-Fi and MQTT details.
2. Replace the two sensor addresses in `caldera.ino` with your own.
3. Upload the sketch to the board.

*Copia `config.example.h` como `config.h`, rellena tus datos, cambia las direcciones de las dos sondas y carga el programa.*

## MQTT topics

| Topic | Direction | Content |
| --- | --- | --- |
| `casa/despacho/temperatura` | Published every 10 s | Flow temperature in °C |
| `casa/despacho/temperatura1` | Published every 10 s | Return temperature in °C |
| `casa/despacho/luz` | Received | `1` turns the pump on, `0` turns it off |

Use a broker with a username and password, and do not expose port 1883 to the Internet: the connection is not encrypted.

## Phone and chart / Móvil y gráfica

Any MQTT client app can send the pump command. These screenshots are from the original 2019 installation; that server no longer exists.

<img src="mqtt.jpg" alt="MQTT app with the pump switch" width="260">

![Chart of both temperatures](plotting.png)

## Changes in version 1.1

- The display keeps working without Wi-Fi or MQTT.
- Pump commands are handled almost immediately instead of waiting up to 10 seconds.
- A disconnected probe shows `--` and is not published.
- The clock follows daylight saving time.
- MQTT uses a username and password, stored outside the sketch.

Version 1.1 compiles for the NodeMCU v2/v3 board, but has not been tested on the original hardware.
