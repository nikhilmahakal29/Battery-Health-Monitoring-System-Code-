#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

//Pins
#define voltagePin A0
#define currentPin A1
#define ONE_WIRE_BUS 2
#define buzzerPin 8
#define ledPin 7

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

float voltageScale = 5.0 / 1023.0;
float dividerRatio = 5.0;   
float currentOffset = 2.5;
float sensitivity = 0.185;

// Timing (non-blocking)
unsigned long previousMillis = 0;
const long interval = 1000;

void setup() {
  Serial.begin(9600);   // HC-05 uses this

  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  sensors.begin();

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(WHITE);
}

void loop() {

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Voltage
    float voltage = analogRead(voltagePin) * voltageScale * dividerRatio;

    // Current
    float voltageCurrent = analogRead(currentPin) * voltageScale;
    float current = (voltageCurrent - currentOffset) / sensitivity;

    // Temperature
    sensors.requestTemperatures();
    float temp = sensors.getTempCByIndex(0);
    if (temp == DEVICE_DISCONNECTED_C) temp = -127;

    // SOC
    float soc = ((voltage - 9.0) / (12.6 - 9.0)) * 100;
    soc = constrain(soc, 0, 100);

    // Health
    String health;
    if (voltage > 11.5 && temp < 40) health = "GOOD";
    else if (voltage > 10.5) health = "AVG";
    else health = "POOR";

    // Status + Alert (no delay)
    String status;

    if (temp > 60) {
      status = "CRITICAL";
      digitalWrite(buzzerPin, HIGH);
      digitalWrite(ledPin, HIGH);
    }
    else if (temp > 50) {
      status = "HIGH";
      digitalWrite(buzzerPin, !digitalRead(buzzerPin)); // blink
      digitalWrite(ledPin, !digitalRead(ledPin));
    }
    else if (soc < 20) {
      status = "LOW";
      digitalWrite(buzzerPin, !digitalRead(buzzerPin));
      digitalWrite(ledPin, !digitalRead(ledPin));
    }
    else {
      status = "NORMAL";
      digitalWrite(buzzerPin, LOW);
      digitalWrite(ledPin, LOW);
    }

    // OLED Display
    display.clearDisplay();

    display.setTextSize(2);
    display.setCursor(0, 0);
    display.print("BAT ");
    display.print(soc, 0);
    display.print("%");

    int bar = map(soc, 0, 100, 0, 120);
    display.drawRect(0, 20, 120, 10, WHITE);
    display.fillRect(0, 20, bar, 10, WHITE);

    display.setTextSize(1);

    display.setCursor(0, 35);
    display.print("V:");
    display.print(voltage, 1);

    display.setCursor(64, 35);
    display.print("I:");
    display.print(current, 1);

    display.setCursor(0, 45);
    display.print("T:");
    display.print(temp, 1);

    display.setCursor(64, 45);
    display.print("H:");
    display.print(health);

    display.setCursor(0, 55);
    display.print("ST:");
    display.print(status);

    display.display();

    // Bluetooth Data (LABELED FORMAT)
    Serial.print("V="); Serial.print(voltage);
    Serial.print(",I="); Serial.print(current);
    Serial.print(",T="); Serial.print(temp);
    Serial.print(",SOC="); Serial.print(soc);
    Serial.print(",H="); Serial.print(health);
    Serial.print(",ST="); Serial.println(status);
  }
}
