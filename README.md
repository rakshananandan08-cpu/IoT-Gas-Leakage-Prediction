# IoT-Based Gas Leakage Prediction System

An embedded IoT project that monitors gas sensor readings and uses moving-average filtering, trend analysis and a rule-based risk-scoring algorithm to classify gas conditions.

## Project Overview

Gas leakage is a serious safety concern in residential and industrial environments. This project explores an embedded monitoring system using an ESP32 and an MQ-5 gas sensor.

The system continuously collects sensor readings, analyses recent changes and generates a heuristic risk score. The resulting classification is displayed on an OLED screen and indicated through LEDs and a buzzer.

## Key Features

- Real-time gas sensor monitoring using MQ-5
- Temperature and humidity monitoring using DHT22
- ESP32-based embedded implementation
- Moving-average sensor data processing
- Trend analysis using historical sensor readings
- Rule-based risk scoring
- LOW, MEDIUM and HIGH risk classification
- OLED display for system information
- LED and buzzer alerts

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main controller |
| MQ-5 | Gas sensing |
| DHT22 | Temperature and humidity sensing |
| SSD1306 OLED | Display |
| Green LED | LOW status |
| Yellow LED | MEDIUM status |
| Red LED | HIGH status |
| Active buzzer | Audible alert |
| Resistors | Circuit protection |

## Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| MQ-5 Analog Output | GPIO 34 |
| DHT22 Data | GPIO 4 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| Buzzer | GPIO 14 |
| Green LED | GPIO 25 |
| Yellow LED | GPIO 26 |
| Red LED | GPIO 27 |

OLED I2C address: `0x3C`

## System Architecture

```text
       MQ-5 Gas Sensor
              |
              v
       ESP32 Controller <---- DHT22
              |
              v
      Sensor Data Processing
              |
              v
       Moving Average
              |
              v
        Trend Analysis
              |
              v
       Risk Score Calculation
              |
              v
       Risk Classification
              |
        +-----+-----+
        |     |     |
        v     v     v
       OLED  LEDs  Buzzer
```

## Risk Scoring Method

The algorithm combines three components:

1. Gas level score
2. Sensor trend score
3. State-based score

The final score is calculated as:

`R = 0.60 PG + 0.25 PT + 0.15 PS`

Where:

- `PG` = Gas level score
- `PT` = Trend score
- `PS` = State-based score

The system classifies the result into three categories:

| Risk Score | Classification |
|---|---|
| Below 30 | LOW |
| 30 to below 70 | MEDIUM |
| 70 and above | HIGH |

**Note:** This is a heuristic risk indicator, not a calibrated probability of a gas leak or a certified gas detection measurement.

## Software and Technologies

- Embedded C/C++
- Arduino IDE
- ESP32
- Sensor interfacing
- I2C communication
- Moving-average filtering
- Probability and random-process concepts
- Rule-based decision logic

## Repository Structure

```text
IoT-Gas-Leakage-Prediction/
│
├── 01_Documentation/
│   └── Project_Report.pdf
│
├── 02_Firmware/
│   └── Gas_Leakage_System/
│       └── Gas_Leakage_System.ino
│
├── 03_Hardware/
│   ├── Components_List.md
│   └── Pin_Connections.md
│
├── 04_Demonstration/
│   ├── Video_Link.md
│   ├── Screenshots/
│   └── GIF/
│
├── 05_Testing_and_Results/
│   └── Testing_Procedure.md
│
├── 06_Research_and_References/
│   ├── References.md
│   └── Datasheets.md
│
├── 07_Project_Images/
│   └── Image_Index.md
│
├── .gitignore
├── LICENSE
└── README.md
```

## Installation and Setup

1. Install the Arduino IDE.
2. Install the ESP32 board package.
3. Install the required libraries:
   - Adafruit GFX Library
   - Adafruit SSD1306
   - DHT sensor library by Adafruit
4. Open `Gas_Leakage_System.ino`.
5. Select the appropriate ESP32 board and COM port.
6. Verify the wiring and upload the firmware.
7. Open Serial Monitor to observe system readings.

## Demonstration

**Project Demonstration Video:** [Watch the demonstration](ADD_YOUR_VIDEO_LINK_HERE)

## Testing and Results

Testing procedures and actual observations are documented in:

`05_Testing_and_Results/Testing_Procedure.md`

Actual test results, photographs and demonstration evidence will be added after hardware verification.

## Future Improvements

- Cloud-based monitoring
- Mobile application integration
- Remote alert notifications
- Sensor calibration and improved gas concentration estimation
- Advanced statistical analysis
- Improved prediction models

## Safety Disclaimer

This project is an educational prototype and must not be used as a replacement for a certified gas leakage detection or safety system.

The MQ-5 sensor requires appropriate warm-up and calibration. Verify its output voltage before connecting it to the ESP32 ADC. Do not expose the prototype to combustible gas indoors or use an open flame for testing.

## License

This project is licensed under the MIT License. See the `LICENSE` file for details.

---

**Project Category:** Embedded Systems | Internet of Things | Sensor Data Processing

**Controller:** ESP32 DevKit V1