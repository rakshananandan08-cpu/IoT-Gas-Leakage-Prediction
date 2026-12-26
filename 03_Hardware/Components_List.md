# Hardware Components

## Project
IoT-Based Gas Leakage Prediction Using Random Processes and Probability Theory

## Bill of Materials

| No. | Component | Quantity | Purpose |
|---:|---|---:|---|
| 1 | ESP32 DevKit V1 | 1 | Reads sensors, processes readings and controls outputs |
| 2 | MQ-5 gas sensor module | 1 | Provides an analog signal that responds to combustible gases |
| 3 | DHT22 temperature and humidity sensor | 1 | Measures ambient temperature and relative humidity |
| 4 | 0.96-inch SSD1306 I2C OLED display | 1 | Displays sensor readings and the risk indicator |
| 5 | Active buzzer module | 1 | Provides an audible indication for the HIGH risk state |
| 6 | Green LED | 1 | LOW risk indication |
| 7 | Yellow LED | 1 | MEDIUM risk indication |
| 8 | Red LED | 1 | HIGH risk indication |
| 9 | 220 Ω or 330 Ω resistors | 3 | Limits LED current; use one in series with each LED |
| 10 | 10 kΩ resistor | 1 | DHT22 data-line pull-up, if required by the sensor/module |
| 11 | Breadboard | 1 | Prototype circuit assembly |
| 12 | Jumper wires | As required | Electrical connections |
| 13 | USB cable | 1 | ESP32 power and programming |

## Notes

- Confirm the exact module versions and quantities against the physical prototype before final publication.
- The MQ-5 sensing element/module may require a suitable supply and warm-up period; follow its datasheet.
- Do not treat the MQ-5 raw ADC value as a gas concentration in ppm without calibration.
- This is an educational prototype, not a certified gas detector. Keep approved safety equipment in service.
