// Project 05: Traffic light with pedestrian button
// K-Electronics
//
// Cars normally have green. When a pedestrian presses the button, the cars
// get yellow, then red, and the pedestrians get a "walk" light. The walk
// light flashes before it ends, then the cars get green again.
//
// The cars always keep green for at least CARS_GREEN_MIN_MS, so pressing the
// button again and again can't stop the traffic.
//
// No delay() anywhere: the program checks the time with millis(), so it can
// notice the button at any moment.

// ----- Pins -----
const int CAR_RED    = 25;
const int CAR_YELLOW = 26;
const int CAR_GREEN  = 27;
const int PED_RED    = 32;
const int PED_GREEN  = 33;
const int BUTTON     = 4;   // other side of the button goes to GND

// ----- Timings (milliseconds) -----
const unsigned long CARS_GREEN_MIN_MS = 5000;  // shortest green for cars
const unsigned long CARS_YELLOW_MS    = 2000;
const unsigned long ALL_RED_MS        = 1000;  // safety gap: everyone red
const unsigned long WALK_MS           = 5000;  // steady walk light
const unsigned long WALK_FLASH_MS     = 3000;  // flashing walk light
const unsigned long FLASH_PERIOD_MS   = 250;   // on/off speed of the flash
const unsigned long DEBOUNCE_MS       = 50;

// ----- States -----
enum State {
  CARS_GREEN_STATE,
  CARS_YELLOW_STATE,
  ALL_RED_BEFORE_WALK,
  WALK_STATE,
  WALK_FLASH_STATE,
  ALL_RED_AFTER_WALK
};

State state = CARS_GREEN_STATE;
unsigned long stateStartedAt = 0;
bool walkRequested = false;

// ----- Helpers -----

// Turns each light on (true) or off (false).
void setLights(bool carRed, bool carYellow, bool carGreen, bool pedRed, bool pedGreen) {
  digitalWrite(CAR_RED,    carRed    ? HIGH : LOW);
  digitalWrite(CAR_YELLOW, carYellow ? HIGH : LOW);
  digitalWrite(CAR_GREEN,  carGreen  ? HIGH : LOW);
  digitalWrite(PED_RED,    pedRed    ? HIGH : LOW);
  digitalWrite(PED_GREEN,  pedGreen  ? HIGH : LOW);
}

const char* stateName(State s) {
  switch (s) {
    case CARS_GREEN_STATE:    return "Cars GREEN";
    case CARS_YELLOW_STATE:   return "Cars YELLOW";
    case ALL_RED_BEFORE_WALK: return "All RED";
    case WALK_STATE:          return "WALK";
    case WALK_FLASH_STATE:    return "WALK (flashing)";
    case ALL_RED_AFTER_WALK:  return "All RED";
  }
  return "?";
}

void enterState(State next) {
  state = next;
  stateStartedAt = millis();
  Serial.print("-> ");
  Serial.println(stateName(next));

  switch (next) {
    case CARS_GREEN_STATE:    setLights(false, false, true,  true,  false); break;
    case CARS_YELLOW_STATE:   setLights(false, true,  false, true,  false); break;
    case ALL_RED_BEFORE_WALK: setLights(true,  false, false, true,  false); break;
    case WALK_STATE:          setLights(true,  false, false, false, true ); break;
    case WALK_FLASH_STATE:    setLights(true,  false, false, false, true ); break;
    case ALL_RED_AFTER_WALK:  setLights(true,  false, false, true,  false); break;
  }
}

// Returns true once per press. Reports the press straight away,
// then ignores the contact bouncing for DEBOUNCE_MS.
bool buttonJustPressed() {
  static int lastReading = HIGH;
  static unsigned long lastChangeAt = 0;

  int reading = digitalRead(BUTTON);
  unsigned long now = millis();

  if (reading != lastReading && now - lastChangeAt >= DEBOUNCE_MS) {
    lastChangeAt = now;
    lastReading = reading;
    return reading == LOW;  // INPUT_PULLUP: LOW means pressed
  }
  return false;
}

// ----- Main program -----

void setup() {
  Serial.begin(115200);

  pinMode(CAR_RED, OUTPUT);
  pinMode(CAR_YELLOW, OUTPUT);
  pinMode(CAR_GREEN, OUTPUT);
  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);

  Serial.println("Traffic light ready. Press the button to cross.");
  enterState(CARS_GREEN_STATE);
}

void loop() {
  unsigned long timeInState = millis() - stateStartedAt;

  // Remember a press, unless pedestrians are already crossing.
  if (buttonJustPressed()) {
    bool crossing = (state == WALK_STATE || state == WALK_FLASH_STATE);
    if (!crossing && !walkRequested) {
      walkRequested = true;
      Serial.println("Button pressed: walk requested");
    }
  }

  switch (state) {
    case CARS_GREEN_STATE:
      if (walkRequested && timeInState >= CARS_GREEN_MIN_MS) {
        enterState(CARS_YELLOW_STATE);
      }
      break;

    case CARS_YELLOW_STATE:
      if (timeInState >= CARS_YELLOW_MS) enterState(ALL_RED_BEFORE_WALK);
      break;

    case ALL_RED_BEFORE_WALK:
      if (timeInState >= ALL_RED_MS) {
        walkRequested = false;  // this request is being served now
        enterState(WALK_STATE);
      }
      break;

    case WALK_STATE:
      if (timeInState >= WALK_MS) enterState(WALK_FLASH_STATE);
      break;

    case WALK_FLASH_STATE: {
      // On for one FLASH_PERIOD_MS, off for the next, and so on.
      bool on = (timeInState / FLASH_PERIOD_MS) % 2 == 0;
      digitalWrite(PED_GREEN, on ? HIGH : LOW);
      if (timeInState >= WALK_FLASH_MS) enterState(ALL_RED_AFTER_WALK);
      break;
    }

    case ALL_RED_AFTER_WALK:
      if (timeInState >= ALL_RED_MS) enterState(CARS_GREEN_STATE);
      break;
  }
}
