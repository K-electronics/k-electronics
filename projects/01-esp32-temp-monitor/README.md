# Project 01: ESP32 Temperature Monitor

An ESP32 reads a temperature and humidity sensor, shows the readings on a small OLED screen, and flashes a red LED when it gets too hot (above 30 °C). It runs entirely in your browser on **wokwi.com**. No hardware needed.

**Why this is a good first build:** it uses the three things almost every embedded project needs: reading a sensor (input), showing information (display), and reacting to it (output). It's simple enough to finish in an afternoon and visual enough to look good in a video.

---

## The files in this folder

| File | What it is | Why it's needed |
|---|---|---|
| `sketch.ino` | The Arduino program that runs on the ESP32. | This is the "brain": read sensor → update screen → decide on the alarm. |
| `diagram.json` | A text description of the circuit: which parts exist and which pins are wired together. | Wokwi draws the circuit from this file. Editing it is the same as rewiring on a breadboard. |
| `libraries.txt` | A list of Arduino libraries (ready-made code for the sensor and display). | Wokwi installs these before it compiles your code. Without them you get "No such file" errors. |
| `README.md` | This file. | Instructions for you, and later the starting point of the guide. |

## The parts (all virtual)

| Part | Job | Connected to |
|---|---|---|
| ESP32 DevKit C | The microcontroller: a small computer that runs the code | — |
| DHT22 | Measures temperature and humidity | Data → GPIO 15, VCC → 3V3, GND → GND |
| SSD1306 OLED, 128×64 | Small screen that talks over I2C (2 wires: SDA and SCL) | SDA → GPIO 21, SCL → GPIO 22, VCC → 3V3, GND → GND |
| Red LED | The alarm light | Anode (+, long leg) → 220 Ω resistor → GPIO 26. Cathode (−) → GND |
| 220 Ω resistor | Limits the current so the LED (and the pin) doesn't burn out | Between GPIO 26 and the LED |

**Why 220 Ω?** The ESP32 pin gives 3.3 V. A red LED drops about 2 V. That leaves 1.3 V across the resistor, so the current is 1.3 V ÷ 220 Ω ≈ 6 mA. That's bright enough to see and well inside what the pin can safely supply.

---

## How to run it on wokwi.com

You don't need an account to try this, but a free account lets you save projects and share links (useful for videos and the portfolio).

1. Go to **wokwi.com** and sign in (optional).
2. Start a new ESP32 project: on the home page, choose **ESP32** and pick the starter template (an empty "Arduino" project for ESP32).
3. You'll see a code editor with tabs at the top: `sketch.ino` and `diagram.json`.
4. **Code:** click the `sketch.ino` tab, select everything (Ctrl+A), delete it, and paste in the contents of `sketch.ino` from this folder.
5. **Circuit:** click the `diagram.json` tab, select everything, delete it, and paste in the contents of `diagram.json` from this folder. The circuit on the right will redraw itself.
6. **Libraries:** click the small arrow or **+** next to the tabs and choose **New file**. Name it exactly `libraries.txt` and paste in the contents of `libraries.txt` from this folder.
   (Another way: open the **Library Manager** tab and add the four libraries listed in that file by name.)
7. Press the green **▶ Play** button. The first compile takes 10–30 seconds.
8. You should see "Temp Monitor" and a temperature of **24.0 C** on the OLED. The Serial Monitor at the bottom prints a reading every 2 seconds.

### Test the alarm

1. While the simulation is running, **click the DHT22 sensor** (the white box). Sliders appear.
2. Drag the temperature above **30 °C**. Within 2 seconds the red LED starts flashing and the screen shows `!! ALARM`.
3. Drag it back below **28 °C**. The alarm switches off.

Why does it switch off at 28 and not 30? That gap is called **hysteresis**. Without it, a temperature hovering at 30.0 °C would switch the alarm on and off every reading. Real thermostats work the same way.

4. Save your project (Ctrl+S, needs an account) and copy its link. You'll use it in the guide, video description and portfolio.

### Tidy the layout (optional)

The parts in `diagram.json` have starting positions, but Wokwi draws the wires automatically, so they may cross. Drag parts around on the canvas to make it neat before you record. Wokwi updates `diagram.json` for you. Copy the new version back into this folder afterwards.

---

## How the code works (short version)

1. **`setup()`** runs once at power-on: starts the serial monitor, the sensor and the display, and shows "Starting...".
2. **`loop()`** runs forever, thousands of times a second. It does **not** use `delay()`. Instead it checks the clock (`millis()`) and only acts when enough time has passed:
   - every 2000 ms → read the sensor, update the alarm, redraw the screen
   - every 250 ms, if the alarm is on → toggle the LED (that makes it flash)
3. **`readSensor()`** gets temperature and humidity. If the reading fails, it keeps the last good value.
4. **`updateAlarm()`** switches the alarm on above 30 °C and off below 28 °C.
5. **`drawScreen()`** clears the display, draws the text, then calls `display.display()`. Nothing appears on screen until that last call.

**Why avoid `delay()`?** `delay(2000)` freezes the whole program for 2 seconds, so the LED couldn't flash while it waits. Checking `millis()` lets the board do several things "at once". This is the most useful pattern you'll learn from this project.

---

## Troubleshooting

| Problem | Likely cause | Fix |
|---|---|---|
| `fatal error: DHT.h: No such file or directory` (or `Adafruit_SSD1306.h`) | Libraries not installed | Check `libraries.txt` exists in Wokwi with the exact name and contents, or add the libraries in the Library Manager. |
| Serial Monitor says "OLED not found" | SDA/SCL wiring or address wrong | Check `diagram.json` has OLED SDA → `esp:21` and SCL → `esp:22`, and the address is `0x3C`. |
| Screen is blank but no error | `diagram.json` wasn't fully replaced | Paste it again, making sure you deleted the old contents first. |
| "Failed to read from DHT22" | Data wire is on the wrong pin | DHT22 `SDA` pin must go to `esp:15` (this matches `DHT_PIN` in the code). |
| LED never lights | Wrong pin, or LED in backwards | Wire must go to `esp:26`. The anode (`A`) connects to the resistor, the cathode (`C`) to GND. |
| Wires look messy | Auto-routing | Drag the parts around (see "Tidy the layout" above). |

---

## Ideas to extend it (future projects or guide "bonus" sections)

- Add a buzzer so the alarm makes a sound.
- Add a potentiometer to set the alarm temperature.
- Show the temperature in °F as well.
- Use the ESP32's Wi-Fi to show readings on a web page (Wokwi supports simulated Wi-Fi).

## What I learned (fill this in)

-
-
-
