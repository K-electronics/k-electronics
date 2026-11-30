<!--
  DRAFT v0.1: written from guides/GUIDE-TEMPLATE.md.
  Still to do before this is finished:
  [ ] Run the project on Wokwi and check every step works exactly as written
  [ ] Take the 3 screenshots (hero.png, wiring.png, working.png) and save them in images/
  [ ] Add your saved Wokwi project link in section 1
  [ ] Copy sketch.ino, diagram.json and libraries.txt from projects/01-esp32-temp-monitor/ into files/
  [ ] Add any problems you or viewers hit to section 7
  [ ] Week 3: if a different project got more interest in Week 2, write that guide first and keep this one for later
  [ ] NOT for sale until you have a licence
-->

# ESP32 Temperature Alarm: build it in 30 minutes, no hardware needed

**Level:** Beginner
**Time:** about 30 minutes
**Tools:** Wokwi (free, in your browser)
**Version:** 0.1 (draft), December 2026

![Finished project: OLED showing the temperature, red alarm LED](images/hero.png)

---

## 1. What it does

You'll build a temperature monitor with an ESP32. It reads a sensor every two seconds, shows the temperature and humidity on a small screen, and flashes a red warning light when it gets above 30 °C. Everything runs in Wokwi, a free simulator in your browser, so you don't need to buy or solder anything.

**What you'll learn:**

- Reading a digital temperature and humidity sensor (DHT22)
- Drawing text on an OLED display over I2C
- Timing with `millis()` instead of `delay()`, so your program can do several things at once
- Hysteresis: why good alarms switch on and off at different temperatures

**What's included:**

- This guide
- `sketch.ino`: the complete, commented code
- `diagram.json`: the circuit, already wired
- `libraries.txt`: the library list
- Link to the working Wokwi project: [ADD LINK]

---

## 2. Parts

| Part | Quantity | What it does |
|---|---|---|
| ESP32 DevKit C | 1 | The microcontroller: a small computer that runs your code |
| DHT22 sensor | 1 | Measures temperature (−40 to 80 °C) and humidity |
| SSD1306 OLED, 128 × 64, I2C | 1 | Small screen, controlled with just 2 data wires |
| Red LED | 1 | The alarm light |
| 220 Ω resistor | 1 | Limits the LED current |

**Want to build it for real later?** Every part here is a common, cheap module. Search for these exact names: "ESP32 DevKitC", "DHT22 module", "0.96 inch SSD1306 I2C OLED".

---

## 3. Wiring

![Wiring diagram in Wokwi](images/wiring.png)

| From | To | Wire colour | Why |
|---|---|---|---|
| DHT22 VCC | ESP32 3V3 | Red | Powers the sensor |
| DHT22 GND | ESP32 GND | Black | Ground (the return path) |
| DHT22 SDA (data) | ESP32 GPIO 15 | Green | The sensor sends its readings on this pin |
| OLED VCC | ESP32 3V3 | Red | Powers the screen |
| OLED GND | ESP32 GND | Black | Ground |
| OLED SDA | ESP32 GPIO 21 | Blue | I2C data |
| OLED SCL | ESP32 GPIO 22 | Gold | I2C clock |
| ESP32 GPIO 26 | 220 Ω resistor | Orange | The alarm signal |
| Resistor | LED anode (long leg) | Orange | |
| LED cathode (short leg) | ESP32 GND | Black | |

**Key idea: why the LED needs a resistor.** An LED doesn't limit its own current. Connected straight to a pin, it would try to draw far too much and could damage the pin. The resistor sets the current:

```
I = (3.3 V − 2.0 V) ÷ 220 Ω ≈ 6 mA
```

That's bright enough to see, and well inside what an ESP32 pin can supply.

**Why pins 21 and 22?** They're the ESP32's default I2C pins. The `Wire` library uses them automatically, so the code doesn't have to mention them.

---

## 4. Set it up step by step

1. Go to **wokwi.com**. Sign in if you want to save your work (free).
2. Start a new project and choose **ESP32**, then the basic Arduino template.
3. Click the **`sketch.ino`** tab. Select all (Ctrl+A), delete, and paste in the `sketch.ino` from this guide's files.
4. Click the **`diagram.json`** tab. Select all, delete, and paste in `diagram.json`. The circuit on the right redraws itself.
5. Click the **arrow next to the tabs** → **New file**. Name it exactly `libraries.txt` and paste in the contents of `libraries.txt`.
6. Press the green **▶ Play** button. The first compile takes up to 30 seconds.

**You should see:** "Temp Monitor" and **24.0 C** on the screen, with "Status: OK" at the bottom. The Serial Monitor at the bottom of the page prints a new reading every 2 seconds.

![Working project](images/working.png)

---

## 5. Code walkthrough

### The big picture

- `setup()` runs **once**: it starts the serial monitor, the sensor and the display.
- `loop()` runs **forever**. It checks the clock. Every 2 seconds it reads the sensor, updates the alarm and redraws the screen. Every 250 ms, if the alarm is on, it toggles the LED.
- Three helper functions keep `loop()` short: `readSensor()`, `updateAlarm()`, `drawScreen()`.

### Part 1: settings at the top

```cpp
const int DHT_PIN = 15;
const int LED_PIN = 26;

const float ALARM_ON_C  = 30.0;  // alarm turns ON above this
const float ALARM_OFF_C = 28.0;  // alarm turns OFF below this
```

Every number you might want to change lives at the top with a clear name. Want the alarm at 35 °C? Change one line. This is a habit worth building from your first project.

### Part 2: timing without `delay()`

```cpp
unsigned long now = millis();

if (now - lastReadTime >= READ_INTERVAL_MS) {
  lastReadTime = now;
  readSensor();
  updateAlarm();
  drawScreen();
}
```

`millis()` is the number of milliseconds since the board started. Each time through `loop()`, we ask: "has it been 2000 ms since the last reading?" If not, we skip it and move on. That's why the LED can keep flashing. With `delay(2000)` the whole program would freeze for two seconds and the LED would stop.

### Part 3: the alarm with hysteresis

```cpp
if (!alarmActive && temperatureC > ALARM_ON_C) {
  alarmActive = true;
} else if (alarmActive && temperatureC < ALARM_OFF_C) {
  alarmActive = false;
}
```

The alarm turns on above 30 °C but only turns off below 28 °C. If both were 30 °C, a temperature sitting at 30.0 would make the alarm flicker on and off with every reading. This 2-degree gap is called **hysteresis**. Your air conditioner works the same way.

### Part 4: drawing on the screen

```cpp
display.clearDisplay();
display.setTextSize(2);
display.setCursor(0, 16);
display.print(temperatureC, 1);
display.print(" C");
display.display();
```

Drawing happens in memory first. `clearDisplay()` wipes it, `setCursor(x, y)` picks the position in pixels, `print()` writes text, and nothing appears on the real screen until **`display.display()`**. Forgetting that last line is the most common reason for a blank screen.

---

## 6. Test it

| Test | How | Expected result |
|---|---|---|
| Normal reading | Press Play and wait 2 seconds | 24.0 C on the screen, "Status: OK" |
| Change the reading | While running, click the DHT22 and drag the temperature slider | Screen updates within 2 seconds |
| Alarm on | Drag the temperature above 30 °C | Red LED flashes, screen shows `!! ALARM` |
| Hysteresis | Drag to 29 °C | Alarm **stays on** |
| Alarm off | Drag below 28 °C | LED stops, "Status: OK" |

---

## 7. Troubleshooting

| Problem | Likely cause | Fix |
|---|---|---|
| `fatal error: DHT.h: No such file or directory` | Libraries not installed | Make sure `libraries.txt` exists, is spelled exactly like that, and contains all four library names |
| Serial Monitor shows "OLED not found" | Screen wiring | OLED SDA must go to GPIO 21 and SCL to GPIO 22 |
| Screen stays blank, no error | Old `diagram.json` still there | Select all in the `diagram.json` tab, delete, paste again |
| "Failed to read from DHT22" | Data wire on the wrong pin | The DHT22's data pin must go to GPIO 15 |
| LED never lights | LED reversed or wrong pin | Anode (A) to the resistor, cathode (C) to GND. Resistor to GPIO 26 |
| Temperature is stuck | Expecting it to change on its own | In Wokwi the sensor only changes when you drag its slider |

---

## 8. Take it further

- **Add a buzzer:** connect a Wokwi buzzer to a free pin and use `tone()` to beep when the alarm is on.
- **Adjustable alarm:** add a potentiometer, read it with `analogRead()`, and map it to a temperature between 20 and 40 °C.
- **Fahrenheit:** `dht.readTemperature(true)` returns °F.
- **Wi-Fi dashboard:** Wokwi simulates Wi-Fi. Serve the readings on a simple web page from the ESP32.

---

## About

Made by [Your name], K-Electronics. [Portfolio link] · [GitHub link]

You may use this code in your own projects. Please don't resell this guide.
