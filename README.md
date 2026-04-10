# 🔋 EV Battery Monitoring System (Arduino + OLED + Bluetooth)

This project is an **EV Battery Monitoring Dashboard** using Arduino. It measures and displays **Voltage, Current, Temperature, State of Charge (SOC), Health, and Status** on an OLED display and sends data via Bluetooth.

---

## 📌 Features

- 📊 Real-time battery monitoring  
- 🔋 State of Charge (SOC) calculation  
- 🌡 Temperature monitoring (DS18B20)  
- ⚡ Voltage & Current measurement  
- 📟 OLED display dashboard (SSD1306)  
- 📡 Bluetooth data transmission (HC-05)  
- 🚨 Safety alerts using buzzer & LED  
- ⏱ Non-blocking timing using `millis()`  

---

## 🧰 Hardware Required

- Arduino (Uno/Nano)  
- OLED Display (128x64, I2C, SSD1306)  
- Voltage Sensor Module  
- Current Sensor (ACS712)  
- DS18B20 Temperature Sensor  
- HC-05 Bluetooth Module  
- Buzzer  
- LED  
- Resistors & wires  
- Battery (e.g., 12V EV battery)  

---

## 🔌 Pin Configuration

| Component          | Arduino Pin |
|-------------------|------------|
| Voltage Sensor     | A0         |
| Current Sensor     | A1         |
| DS18B20 Data       | D2         |
| Buzzer             | D8         |
| LED                | D7         |
| OLED (I2C)         | SDA, SCL   |

---

## 📦 Libraries Used

Install these libraries from Arduino Library Manager:

- Adafruit GFX  
- Adafruit SSD1306  
- OneWire  
- DallasTemperature  

---

## ⚙️ Working Explanation

### 1. Voltage Measurement
Reads analog value from A0 and converts it using a voltage divider.

### 2. Current Measurement
Uses ACS712 sensor with offset (2.5V) and sensitivity.

### 3. Temperature
Reads temperature from DS18B20 sensor.

### 4. SOC (State of Charge)
