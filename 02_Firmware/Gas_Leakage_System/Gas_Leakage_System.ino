#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ---------------- PIN DEFINITIONS ----------------
#define MQ5_PIN       34
#define DHT_PIN       4
#define DHT_TYPE      DHT22
#define OLED_SDA      21
#define OLED_SCL      22
#define GREEN_LED     25
#define YELLOW_LED    26
#define RED_LED       27
#define BUZZER        14

// ---------------- OLED SETTINGS ----------------
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ---------------- DHT ----------------
DHT dht(DHT_PIN, DHT_TYPE);

// ---------------- RANDOM-PROCESS WINDOW ----------------
const int WINDOW_SIZE = 10;
int gasHistory[WINDOW_SIZE];
int historyIndex = 0;
int sampleCount = 0;

// ---------------- INITIAL GAS THRESHOLDS ----------------
// These are starting ADC thresholds from the project report.
// They must be calibrated for the actual sensor and environment.
const int NORMAL_GAS = 700;
const int DANGER_GAS = 2500;

// ---------------- DISCRETE PROCESS STATES ----------------
enum GasState { STATE_LOW, STATE_MEDIUM, STATE_HIGH };
GasState previousState = STATE_LOW;
GasState currentState = STATE_LOW;

// Function declarations
float calculateAverage();
float calculateTrend();
float calculateGasProbability(float gas);
float calculateTrendProbability(float trend);
float calculateStateProbability();
void printState(GasState state);

// ================= SETUP =================
void setup()
{
  Serial.begin(115200);
  analogReadResolution(12);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  dht.begin();
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println("OLED ERROR!");
    while (true)
    {
      delay(1000);
    }
  }

  // Startup screen
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(15, 5);
  display.println("GAS LEAKAGE");
  display.setCursor(15, 20);
  display.println("PREDICTION");
  display.setCursor(15, 40);
  display.println("Starting...");
  display.display();
  delay(3000);

  // Initialize the ten-sample history buffer
  for (int i = 0; i < WINDOW_SIZE; i++)
  {
    gasHistory[i] = 0;
  }

  Serial.println();
  Serial.println("====================================");
  Serial.println(" IoT GAS LEAKAGE PREDICTION SYSTEM");
  Serial.println(" Probability + Random Process");
  Serial.println("====================================");
}

// ================= MAIN LOOP =================
void loop()
{
  // 1. Read MQ-5 analog output
  int gasValue = analogRead(MQ5_PIN);

  // 2. Read DHT22 temperature and humidity
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Keep display/logging values defined if a DHT read fails.
  if (isnan(temperature)) temperature = 0;
  if (isnan(humidity)) humidity = 0;

  // 3. Store the gas sample in a circular buffer
  gasHistory[historyIndex] = gasValue;
  historyIndex++;

  if (historyIndex >= WINDOW_SIZE)
  {
    historyIndex = 0;
  }

  if (sampleCount < WINDOW_SIZE)
  {
    sampleCount++;
  }

  // 4. Calculate moving average and trend
  float averageGas = calculateAverage();
  float gasTrend = calculateTrend();

  // 5. Calculate gas-level and trend scores (0 to 100)
  float gasProbability = calculateGasProbability(averageGas);
  float trendProbability = calculateTrendProbability(gasTrend);

  // 6. Determine the current discrete state
  previousState = currentState;

  if (gasProbability < 30)
  {
    currentState = STATE_LOW;
  }
  else if (gasProbability < 70)
  {
    currentState = STATE_MEDIUM;
  }
  else
  {
    currentState = STATE_HIGH;
  }

  // 7. Calculate state score
  float stateProbability = calculateStateProbability();

  // 8. Combine the three heuristic scores:
  // 60% gas level, 25% trend, 15% state
  float leakageProbability =
      (0.60 * gasProbability)
    + (0.25 * trendProbability)
    + (0.15 * stateProbability);

  if (leakageProbability < 0) leakageProbability = 0;
  if (leakageProbability > 100) leakageProbability = 100;

  // 9. Classify risk and control LEDs/buzzer
  String risk;

  if (leakageProbability < 30)
  {
    risk = "LOW";
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);
  }
  else if (leakageProbability < 70)
  {
    risk = "MEDIUM";
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);
  }
  else
  {
    risk = "HIGH";
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }

  // 10. Update OLED
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("GAS LEAK PREDICTION");

  display.setCursor(0, 12);
  display.print("Gas: ");
  display.println(gasValue);

  display.setCursor(0, 22);
  display.print("Avg: ");
  display.println((int)averageGas);

  display.setCursor(0, 32);
  display.print("T:");
  display.print(temperature, 1);
  display.print("C H:");
  display.print(humidity, 1);
  display.println("%");

  display.setCursor(0, 42);
  display.print("Risk score: ");
  display.print((int)leakageProbability);
  display.println("/100");

  display.setCursor(0, 54);
  display.print("Status: ");
  display.println(risk);

  display.display();

  // 11. Print diagnostic information to Serial Monitor
  Serial.println();
  Serial.println("------------------------------------");
  Serial.print("Gas Reading       : ");
  Serial.println(gasValue);
  Serial.print("Average Gas       : ");
  Serial.println(averageGas);
  Serial.print("Temperature       : ");
  Serial.print(temperature);
  Serial.println(" C");
  Serial.print("Humidity          : ");
  Serial.print(humidity);
  Serial.println(" %");
  Serial.print("Gas Level Score   : ");
  Serial.print(gasProbability);
  Serial.println(" / 100");
  Serial.print("Gas Trend         : ");
  Serial.println(gasTrend);
  Serial.print("Trend Score       : ");
  Serial.print(trendProbability);
  Serial.println(" / 100");
  Serial.print("Process State     : ");
  printState(currentState);
  Serial.print("State Score       : ");
  Serial.print(stateProbability);
  Serial.println(" / 100");
  Serial.print("FINAL RISK SCORE  : ");
  Serial.print(leakageProbability);
  Serial.println(" / 100");
  Serial.print("RISK LEVEL        : ");
  Serial.println(risk);

  delay(2000);
}

// ================= MOVING AVERAGE =================
float calculateAverage()
{
  if (sampleCount == 0)
  {
    return 0;
  }

  long sum = 0;

  for (int i = 0; i < sampleCount; i++)
  {
    sum += gasHistory[i];
  }

  return (float)sum / sampleCount;
}

// ================= TREND =================
float calculateTrend()
{
  if (sampleCount < 2)
  {
    return 0;
  }

  int newestIndex;
  if (historyIndex == 0)
  {
    newestIndex = WINDOW_SIZE - 1;
  }
  else
  {
    newestIndex = historyIndex - 1;
  }

  int oldestIndex;
  if (sampleCount < WINDOW_SIZE)
  {
    oldestIndex = 0;
  }
  else
  {
    oldestIndex = historyIndex;
  }

  float newest = gasHistory[newestIndex];
  float oldest = gasHistory[oldestIndex];

  return newest - oldest;
}

// ================= GAS-LEVEL SCORE =================
float calculateGasProbability(float gas)
{
  float score =
      ((gas - NORMAL_GAS) / (float)(DANGER_GAS - NORMAL_GAS))
      * 100.0;

  if (score < 0) score = 0;
  if (score > 100) score = 100;

  return score;
}

// ================= TREND SCORE =================
// A rising change of +500 ADC counts maps to 100.
// Falling or zero change maps to 0.
float calculateTrendProbability(float trend)
{
  float score = (trend / 500.0) * 100.0;

  if (score < 0) score = 0;
  if (score > 100) score = 100;

  return score;
}

// ================= STATE SCORE =================
// Hand-assigned scores from the project's state-transition table.
float calculateStateProbability()
{
  if (currentState == STATE_LOW)
  {
    if (previousState == STATE_LOW) return 10;
    else if (previousState == STATE_MEDIUM) return 20;
    else return 15;
  }
  else if (currentState == STATE_MEDIUM)
  {
    if (previousState == STATE_MEDIUM) return 60;
    else if (previousState == STATE_HIGH) return 65;
    else return 50;
  }
  else
  {
    if (previousState == STATE_HIGH) return 100;
    else if (previousState == STATE_MEDIUM) return 85;
    else return 75;
  }
}

// ================= PRINT STATE =================
void printState(GasState state)
{
  if (state == STATE_LOW)
  {
    Serial.println("LOW");
  }
  else if (state == STATE_MEDIUM)
  {
    Serial.println("MEDIUM");
  }
  else
  {
    Serial.println("HIGH");
  }
}
