// Version 1.1  December 2026 (first version: March 2019)
// Reads two DS18B20 probes, shows them on a 20x4 LCD, publishes them by MQTT
// and switches the circulation pump when a command arrives.
// This version does not use the buttons.
#include <ESP8266WiFi.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <time.h>
#include "config.h"  // copy config.example.h to config.h

// DS18B20 data wire
#define ONE_WIRE_BUS D3
// Pump relay (GPIO2, also the built-in LED). It is active LOW.
#define PUMP_PIN 2
// Same start-up state as the 2019 version: the pump starts ON.
const bool PUMP_ON_AT_BOOT = true;

const char* TOPIC_FLOW   = "casa/despacho/temperatura";
const char* TOPIC_RETURN = "casa/despacho/temperatura1";
const char* TOPIC_PUMP   = "casa/despacho/luz";

const unsigned long READ_INTERVAL_MS = 10000;
const unsigned long RETRY_INTERVAL_MS = 5000;
// Spain, with automatic daylight saving time
const char* TIME_ZONE = "CET-1CEST,M3.5.0/2,M10.5.0/3";

// chars
byte termometru[8] = //icon for termometer
{
  B00100,
  B01010,
  B01010,
  B01010,
  B01110,
  B11111,
  B11111,
  B01110
};
byte subida[8]=
{
  B00100,
  B01110,
  B11111,
  B11111,
  B00100,
  B00100,
  B00100,
  B00100
};

byte bajada[8]=
{
  B00100,
  B00100,
  B00100,
  B00100,
  B11111,
  B11111,
  B01110,
  B00100
};
byte punto[8]={
  B11000,
  B11000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};
byte tempe[8] =
{
 B11011,
  B11010,
  B00010,
  B00011,
  B00000,
  B00000,
  B00000,
  B00000 
};

const char* const DAYS[7] = {"Domingo", "Lunes", "Martes", "Miercoles", "Jueves", "Viernes", "Sabado"};

// 20x4 display at address 0x27
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Replace these with the addresses of your own probes
DeviceAddress flowSensor   = {0x28, 0xFF, 0xC1, 0xD3, 0xA4, 0x15, 0x01, 0x0B};
DeviceAddress returnSensor = {0x28, 0xFF, 0x27, 0xCE, 0xA4, 0x15, 0x01, 0xE8};

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature probes(&oneWire);
WiFiClient espClient;
PubSubClient client(espClient);

bool pumpOn = PUMP_ON_AT_BOOT;
unsigned long lastRead = 0;
unsigned long lastRetry = 0;

// Writes a full 20-character row, so no old text is left behind
void printRow(byte row, const char* text) {
  char line[21];
  snprintf(line, sizeof(line), "%-20s", text);
  lcd.setCursor(0, row);
  lcd.print(line);
}

void setPump(bool on) {
  pumpOn = on;
  digitalWrite(PUMP_PIN, on ? LOW : HIGH);
  printRow(3, on ? "ACTIVADO" : "DESACTIVADO");
}

void callback(char* topic, byte* payload, unsigned int length) {
  // Accept only "1" (on) or "0" (off); ignore anything else
  if (length != 1) return;
  if (payload[0] == '1') setPump(true);
  else if (payload[0] == '0') setPump(false);
}

void setup() {
  digitalWrite(PUMP_PIN, PUMP_ON_AT_BOOT ? LOW : HIGH);
  pinMode(PUMP_PIN, OUTPUT);
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();
  lcd.createChar(1, termometru);
  lcd.createChar(2, subida);
  lcd.createChar(3, bajada);
  lcd.createChar(4, punto);
  lcd.createChar(5, tempe);
  setPump(PUMP_ON_AT_BOOT);

  probes.begin();
  probes.setResolution(flowSensor, 9);
  probes.setResolution(returnSensor, 9);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);  // reconnects on its own
  configTime(TIME_ZONE, "pool.ntp.org");

  client.setServer(MQTT_SERVER, MQTT_PORT);
  client.setCallback(callback);
}

// Tries once every few seconds, so the display keeps working without network
void connectMqtt() {
  if (client.connected() || WiFi.status() != WL_CONNECTED) return;
  if (lastRetry != 0 && millis() - lastRetry < RETRY_INTERVAL_MS) return;
  lastRetry = millis();

  String clientId = "boiler-" + String(ESP.getChipId(), HEX);
  if (client.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD)) {
    client.subscribe(TOPIC_PUMP);
    Serial.println("MQTT connected");
  } else {
    Serial.print("MQTT failed, rc=");
    Serial.println(client.state());
  }
}

// Leaves "--" in text and publishes nothing if the probe does not answer
void readProbe(DeviceAddress probe, const char* topic, char* text, size_t size) {
  float celsius = probes.getTempC(probe);
  if (celsius == DEVICE_DISCONNECTED_C) {
    snprintf(text, size, "--");
    return;
  }
  dtostrf(celsius, 1, 2, text);
  client.publish(topic, text);
}

void showClock() {
  time_t now = time(nullptr);
  if (now < 1600000000) {
    printRow(0, "Sin hora");
    return;
  }
  struct tm* t = localtime(&now);
  char line[32];
  snprintf(line, sizeof(line), "%s, %02d:%02d", DAYS[t->tm_wday], t->tm_hour, t->tm_min);
  printRow(0, line);
}

void readAndShow() {
  char flow[12];
  char back[12];
  probes.requestTemperatures();
  readProbe(flowSensor, TOPIC_FLOW, flow, sizeof(flow));
  readProbe(returnSensor, TOPIC_RETURN, back, sizeof(back));

  showClock();
  printRow(1, "");
  lcd.setCursor(0, 1);
  lcd.write(1);
  lcd.write(4);
  lcd.write(2);
  lcd.print(" ");
  lcd.print(flow);
  lcd.write(5);
  lcd.print(" ");
  lcd.write(3);
  lcd.print(" ");
  lcd.print(back);
  lcd.write(5);
}

void loop() {
  connectMqtt();
  client.loop();

  if (lastRead == 0 || millis() - lastRead >= READ_INTERVAL_MS) {
    lastRead = millis();
    readAndShow();
  }
}
