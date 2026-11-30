/*
  ESP32 Temperature Monitor
  Ebaid Electronics, project 01

  What it does:
    - Reads temperature and humidity from a DHT22 sensor every 2 seconds
    - Shows the readings on a 128x64 OLED display
    - Flashes a red LED and shows "ALARM" when the temperature goes above 30 C

  Wiring (also defined in diagram.json):
    DHT22 data  -> GPIO 15
    OLED SDA    -> GPIO 21   (the ESP32's default I2C data pin)
    OLED SCL    -> GPIO 22   (the ESP32's default I2C clock pin)
    Red LED     -> GPIO 26 through a 220 ohm resistor
*/

#include <Wire.h>              // I2C communication (used by the OLED)
#include <Adafruit_GFX.h>      // Drawing text and shapes
#include <Adafruit_SSD1306.h>  // Driver for the SSD1306 OLED chip
#include <DHT.h>               // Driver for the DHT22 sensor

// ---------- Pins ----------
const int DHT_PIN = 15;
const int LED_PIN = 26;

// ---------- Display ----------
const int SCREEN_WIDTH  = 128;
const int SCREEN_HEIGHT = 64;
const uint8_t OLED_ADDRESS = 0x3C;  // The usual I2C address for these displays
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);  // -1 = no reset pin

// ---------- Sensor ----------
DHT dht(DHT_PIN, DHT22);

// ---------- Alarm settings ----------
// Two thresholds instead of one ("hysteresis"). Without this, a temperature
// sitting at exactly 30.0 C would make the alarm switch on and off constantly.
const float ALARM_ON_C  = 30.0;  // alarm turns ON above this
const float ALARM_OFF_C = 28.0;  // alarm turns OFF below this

// ---------- Timing ----------
// The DHT22 can only be read about once every 2 seconds.
const unsigned long READ_INTERVAL_MS  = 2000;
const unsigned long BLINK_INTERVAL_MS = 250;

unsigned long lastReadTime  = 0;
unsigned long lastBlinkTime = 0;
bool alarmActive = false;
bool ledState    = false;

float temperatureC = NAN;  // NAN = "not a number", meaning no reading yet
float humidity     = NAN;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED not found. Check the SDA/SCL wiring.");
    while (true) {
      delay(1000);  // Stop here: there is no point continuing without a display
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Temp Monitor");
  display.println("Starting...");
  display.display();

  Serial.println("ESP32 Temperature Monitor started");
}

void loop() {
  unsigned long now = millis();  // Milliseconds since the board started

  // 1. Read the sensor every 2 seconds, without using delay()
  if (now - lastReadTime >= READ_INTERVAL_MS) {
    lastReadTime = now;
    readSensor();
    updateAlarm();
    drawScreen();
  }

  // 2. Flash the LED while the alarm is active
  if (alarmActive) {
    if (now - lastBlinkTime >= BLINK_INTERVAL_MS) {
      lastBlinkTime = now;
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState ? HIGH : LOW);
    }
  } else if (ledState) {
    ledState = false;
    digitalWrite(LED_PIN, LOW);
  }
}

void readSensor() {
  float t = dht.readTemperature();  // Celsius
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("Failed to read from DHT22. Check its wiring.");
    return;  // Keep the last good reading
  }

  temperatureC = t;
  humidity = h;

  Serial.print("Temperature: ");
  Serial.print(temperatureC, 1);
  Serial.print(" C   Humidity: ");
  Serial.print(humidity, 1);
  Serial.println(" %");
}

void updateAlarm() {
  if (isnan(temperatureC)) {
    return;
  }
  if (!alarmActive && temperatureC > ALARM_ON_C) {
    alarmActive = true;
    Serial.println(">>> ALARM ON: temperature too high");
  } else if (alarmActive && temperatureC < ALARM_OFF_C) {
    alarmActive = false;
    Serial.println(">>> Alarm off: temperature back to normal");
  }
}

void drawScreen() {
  display.clearDisplay();

  // Title
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Temp Monitor");

  // Large temperature
  display.setTextSize(2);
  display.setCursor(0, 16);
  if (isnan(temperatureC)) {
    display.print("--.- C");
  } else {
    display.print(temperatureC, 1);
    display.print(" C");
  }

  // Humidity
  display.setTextSize(1);
  display.setCursor(0, 38);
  display.print("Humidity: ");
  if (isnan(humidity)) {
    display.print("--");
  } else {
    display.print(humidity, 0);
  }
  display.print(" %");

  // Status line
  display.setCursor(0, 54);
  if (alarmActive) {
    display.print("!! ALARM: > ");
    display.print(ALARM_ON_C, 0);
    display.print(" C !!");
  } else {
    display.print("Status: OK");
  }

  display.display();  // Nothing appears until this is called
}
