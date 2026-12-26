# Pin Connections

## ESP32 DevKit V1 connections

| Module / Component | Module pin | ESP32 connection |
|---|---|---|
| MQ-5 gas sensor | VCC | VIN / suitable module supply, as required by the module |
| MQ-5 gas sensor | GND | GND |
| MQ-5 gas sensor | AO | GPIO34 through a suitable voltage divider if needed |
| DHT22 | VCC | 3V3 |
| DHT22 | DATA | GPIO4 |
| DHT22 | GND | GND |
| SSD1306 OLED | VCC | 3V3 |
| SSD1306 OLED | GND | GND |
| SSD1306 OLED | SDA | GPIO21 |
| SSD1306 OLED | SCL | GPIO22 |
| Green LED | Anode through series resistor | GPIO25 |
| Green LED | Cathode | GND |
| Yellow LED | Anode through series resistor | GPIO26 |
| Yellow LED | Cathode | GND |
| Red LED | Anode through series resistor | GPIO27 |
| Red LED | Cathode | GND |
| Active buzzer | Signal / positive | GPIO14, subject to module current requirements |
| Active buzzer | Negative / GND | GND |

## Electrical safety checks

1. **ESP32 GPIO voltage:** ESP32 GPIOs are not 5 V tolerant. Measure the MQ-5 module's AO voltage under expected operating conditions before connecting it to GPIO34. If AO can exceed 3.3 V, use a correctly calculated voltage divider or suitable signal-conditioning circuit.
2. **Common ground:** Connect the grounds of the ESP32 and sensor/output modules together, unless the circuit uses an intentionally isolated interface.
3. **Buzzer drive:** Check the buzzer module's current requirement. If it exceeds the safe GPIO drive capability, use a transistor or suitable driver stage.
4. **DHT22 pull-up:** Use the sensor/module datasheet to confirm whether an external pull-up is needed. The project report specifies a 10 kΩ pull-up to 3.3 V.
5. **MQ-5 warm-up and calibration:** Allow the sensor to warm up as specified by its datasheet. The project's ADC thresholds are initial design values, not calibrated gas concentrations.

## Firmware pin definitions

```cpp
#define MQ5_PIN       34
#define DHT_PIN       4
#define OLED_SDA      21
#define OLED_SCL      22
#define GREEN_LED     25
#define YELLOW_LED    26
#define RED_LED       27
#define BUZZER        14
```

## Scope and safety

This pin map records the connections described in the project report. Verify it against the actual assembled hardware before wiring or publishing. This educational prototype is not a certified gas detector and must not replace an approved gas safety device. Never release combustible gas into a room or use a flame to test the sensor.
