# Testing Procedure and Results

## 1. Objective
To verify the operation of the IoT-Based Gas Leakage Prediction System, including sensor readings, trend analysis, risk classification and alert indicators.

## 2. Testing Environment
- Controller: ESP32 DevKit V1
- Gas sensor: MQ-5
- Temperature and humidity sensor: DHT22
- Display: SSD1306 OLED
- Indicators: Green, Yellow and Red LEDs
- Alert: Buzzer

## 3. Test Cases

| Test | Procedure | Expected Result |
|---|---|---|
| Power-on test | Power the ESP32 | System starts successfully |
| Gas sensor test | Observe MQ-5 readings | Gas readings appear |
| Temperature test | Observe DHT22 readings | Temperature and humidity appear |
| Display test | Check OLED | Readings and risk status appear |
| Trend analysis | Observe changing sensor readings | Trend score updates |
| LOW-risk test | Observe normal sensor conditions | LOW classification |
| MEDIUM-risk test | Observe moderately elevated readings | MEDIUM classification |
| HIGH-risk test | Observe sufficiently elevated readings | HIGH classification |
| Alert test | Check indicators and buzzer | Corresponding alerts activate |

## 4. Actual Test Results

Record your observations after testing the physical prototype.

| Test | Actual Observation | Status |
|---|---|---|
| Power-on | To be recorded | Pending |
| Gas sensor | To be recorded | Pending |
| Temperature and humidity | To be recorded | Pending |
| OLED display | To be recorded | Pending |
| Trend analysis | To be recorded | Pending |
| Risk classification | To be recorded | Pending |
| LED and buzzer | To be recorded | Pending |

## 5. Important Note
The risk score is a heuristic indicator based on sensor readings and trend analysis. It is not a calibrated probability of a gas leak or a certified gas detection measurement.

## 6. Safety
Do not intentionally release combustible gas indoors or use an open flame during testing. Verify sensor wiring and voltage levels before powering the system.