/*
  ESP32 Reaction-Time Game
  K-Electronics, project 03

  How to play:
    1. Press the button to start.
    2. Wait. After a random 1-4 seconds the green LED turns on.
    3. Press the button as fast as you can. Your time shows on the screen in milliseconds.
    4. Press too early and it's a false start.
    The best time is remembered until you restart the simulation.

  Wiring (also defined in diagram.json):
    Button      -> GPIO 4 and GND   (uses the ESP32's internal pull-up resistor)
    Green LED   -> GPIO 26 through a 220 ohm resistor
    OLED SDA    -> GPIO 21
    OLED SCL    -> GPIO 22
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- Pins ----------
const int BUTTON_PIN = 4;
const int LED_PIN    = 26;

// ---------- Display ----------
Adafruit_SSD1306 display(128, 64, &Wire, -1);
const uint8_t OLED_ADDRESS = 0x3C;

// ---------- Timing ----------
const unsigned long DEBOUNCE_MS     = 50;    // ignore button "bounce" for this long
const unsigned long MIN_WAIT_MS     = 1000;  // shortest random wait before GO
const unsigned long MAX_WAIT_MS     = 4000;  // longest random wait before GO
const unsigned long MESSAGE_HOLD_MS = 1500;  // how long results stay before you can restart

// ---------- Game states ----------
// The game is always in exactly one of these states. This pattern is called a
// "state machine" and it's how most embedded programs are organised.
enum GameState {
  STATE_IDLE,         // "Press to start"
  STATE_WAITING,      // random wait, LED off
  STATE_GO,           // LED on, timing the reaction
  STATE_RESULT,       // showing your time
  STATE_FALSE_START   // pressed too early
};

GameState state = STATE_IDLE;
unsigned long stateStartTime = 0;  // when we entered the current state
unsigned long waitDuration   = 0;  // random wait chosen for this round
unsigned long lastReaction   = 0;
unsigned long bestReaction   = 0;  // 0 = no best yet

// ---------- Button handling ----------
// Returns true once each time the button is pressed down.
// The press is reported immediately (so it doesn't add delay to your time);
// after that, changes are ignored for DEBOUNCE_MS so bounce isn't counted twice.
bool buttonJustPressed() {
  static bool stableState = HIGH;          // HIGH = not pressed (because of the pull-up)
  static unsigned long lastChangeTime = 0;

  bool reading = digitalRead(BUTTON_PIN);
  unsigned long now = millis();

  if (reading != stableState && now - lastChangeTime >= DEBOUNCE_MS) {
    stableState = reading;
    lastChangeTime = now;
    return stableState == LOW;             // LOW = pressed
  }
  return false;
}

// ---------- Screen helpers ----------
void showScreen(const char* line1, const char* line2, const char* line3) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(line1);
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print(line2);
  display.setTextSize(1);
  display.setCursor(0, 50);
  display.print(line3);
  display.display();
}

void showIdle() {
  char best[24];
  if (bestReaction == 0) {
    snprintf(best, sizeof(best), "Best: --");
  } else {
    snprintf(best, sizeof(best), "Best: %lu ms", bestReaction);
  }
  showScreen("Reaction Game", "Press!", best);
}

void enterState(GameState newState) {
  state = newState;
  stateStartTime = millis();
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // no external resistor needed
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED not found. Check the SDA/SCL wiring.");
    while (true) {
      delay(1000);
    }
  }
  display.setTextColor(SSD1306_WHITE);

  // Note: on the ESP32, random() uses the chip's hardware random number
  // generator, so no randomSeed() is needed.
  showIdle();
  Serial.println("Reaction game ready. Press the button to start.");
}

void loop() {
  bool pressed = buttonJustPressed();
  unsigned long now = millis();
  unsigned long timeInState = now - stateStartTime;

  switch (state) {
    case STATE_IDLE:
      if (pressed) {
        waitDuration = random(MIN_WAIT_MS, MAX_WAIT_MS + 1);
        showScreen("Get ready...", "Wait...", "Press when LED is on");
        enterState(STATE_WAITING);
      }
      break;

    case STATE_WAITING:
      if (pressed) {
        // Pressed before the LED came on
        showScreen("Too early!", "FALSE", "START - try again");
        Serial.println("False start");
        enterState(STATE_FALSE_START);
      } else if (timeInState >= waitDuration) {
        digitalWrite(LED_PIN, HIGH);
        showScreen("", "GO!", "");
        enterState(STATE_GO);
      }
      break;

    case STATE_GO:
      if (pressed) {
        lastReaction = timeInState;
        digitalWrite(LED_PIN, LOW);

        bool newBest = (bestReaction == 0 || lastReaction < bestReaction);
        if (newBest) {
          bestReaction = lastReaction;
        }

        char timeText[16];
        snprintf(timeText, sizeof(timeText), "%lu ms", lastReaction);
        showScreen(newBest ? "NEW BEST!" : "Your time:", timeText, "Press to play again");

        Serial.print("Reaction time: ");
        Serial.print(lastReaction);
        Serial.println(" ms");
        enterState(STATE_RESULT);
      }
      break;

    case STATE_RESULT:
    case STATE_FALSE_START:
      // Ignore presses for a moment so you can read the result
      if (timeInState >= MESSAGE_HOLD_MS && pressed) {
        showIdle();
        enterState(STATE_IDLE);
      }
      break;
  }
}
