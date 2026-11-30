/*
  Smart Stove Thermoregulator (auto-stove)
  Arduino Uno R3 + DS18B20 + L298N + вентилятор 12 В + LCD 16x2 (I2C)

  Логика:
    - Температура <= T_ON  -> вентилятор ВКЛ
    - Температура >= T_OFF -> вентилятор ВЫКЛ
    - Между порогами вентилятор сохраняет текущее состояние (гистерезис)
    - Датчик не отвечает   -> вентилятор ВЫКЛ (безопасный режим)
*/

#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- Пины ----------
#define ONE_WIRE_PIN 2   // DATA (жёлтый провод) от DS18B20
#define FAN_IN1      7   // IN1 на L298N
#define FAN_IN2      8   // IN2 на L298N

// ---------- Пороги (°C) ----------
const float T_ON  = 30.0;  // включить вентилятор при T <= 30
const float T_OFF = 60.0;  // выключить вентилятор при T >= 60 (можно 55)

OneWire oneWire(ONE_WIRE_PIN);
DallasTemperature sensors(&oneWire);

// Адрес дисплея обычно 0x27, иногда 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

bool fanOn = false;

void setFan(bool state) {
  fanOn = state;
  digitalWrite(FAN_IN1, state ? HIGH : LOW);
  digitalWrite(FAN_IN2, LOW);
}

void showTemp(float t) {
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(t, 1);
  lcd.write(223);          // символ градуса
  lcd.print("C   ");       // пробелы затирают остатки старого текста
}

void showFan() {
  lcd.setCursor(0, 1);
  lcd.print(fanOn ? "Fan: ON         " : "Fan: OFF        ");
}

void showError() {
  lcd.setCursor(0, 0);
  lcd.print("Sensor error!   ");
  lcd.setCursor(0, 1);
  lcd.print("Fan: OFF        ");
}

void setup() {
  Serial.begin(9600);
  pinMode(FAN_IN1, OUTPUT);
  pinMode(FAN_IN2, OUTPUT);
  setFan(false);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Stove");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  sensors.begin();

  // При запуске: если печка холоднее T_OFF, сразу включаем вентилятор
  sensors.requestTemperatures();
  float t0 = sensors.getTempCByIndex(0);
  if (t0 != DEVICE_DISCONNECTED_C && t0 < T_OFF) {
    setFan(true);
  }
  delay(1500);
  lcd.clear();
}

void loop() {
  sensors.requestTemperatures();
  float t = sensors.getTempCByIndex(0);

  // Датчик отключился - вентилятор выключаем для безопасности
  if (t == DEVICE_DISCONNECTED_C) {
    setFan(false);
    showError();
    Serial.println("Ошибка датчика! Вентилятор выключен.");
    delay(1000);
    return;
  }

  if (!fanOn && t <= T_ON)  setFan(true);   // остыла до T_ON - включаем
  if (fanOn  && t >= T_OFF) setFan(false);  // нагрелась до T_OFF - выключаем

  showTemp(t);
  showFan();

  Serial.print("Температура: ");
  Serial.print(t, 1);
  Serial.print(" C | Вентилятор: ");
  Serial.println(fanOn ? "ВКЛ" : "ВЫКЛ");

  delay(1000);
}
