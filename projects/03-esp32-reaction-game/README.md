# Project 03: ESP32 Reaction-Time Game

Press the button to start. After a random wait, a green LED comes on. Press as fast as you can and the OLED shows your reaction time in milliseconds. Press too early and it's a false start. Your best time is remembered.

**Why this project:** it's fun to film (viewers want to try to beat your score), and it teaches two things Project 01 didn't:

1. **Reading a button properly:** using the internal pull-up resistor and handling "bounce".
2. **A state machine:** organising a program into clear states (idle → waiting → go → result). Nearly every real embedded product works like this.

It reuses the OLED wiring from Project 01, so you already know half the circuit.

## Files

| File | What it is |
|---|---|
| `sketch.ino` | The game code |
| `diagram.json` | The circuit for Wokwi |
| `libraries.txt` | Libraries Wokwi installs (only the two display libraries this time) |

## Parts and wiring

| Part | Connected to | Why |
|---|---|---|
| ESP32 DevKit C | — | Runs the game |
| SSD1306 OLED | SDA → GPIO 21, SCL → GPIO 22, VCC → 3V3, GND → GND | Same as Project 01 |
| Pushbutton | One side → GPIO 4, other side → GND | Pressing it connects GPIO 4 to GND |
| Green LED + 220 Ω resistor | GPIO 26 → resistor → LED anode, cathode → GND | The "GO" signal |

**Why no resistor on the button?** The code uses `INPUT_PULLUP`. That switches on a resistor *inside* the ESP32 that holds the pin at 3.3 V (HIGH). Pressing the button connects the pin to GND, so it reads LOW. That's why the code treats **LOW as pressed**, which surprises most beginners.

## How to run it on wokwi.com

Same steps as Project 01:

1. wokwi.com → new **ESP32** project.
2. Replace `sketch.ino` with this folder's `sketch.ino`.
3. Replace `diagram.json` with this folder's `diagram.json`.
4. Add a new file called `libraries.txt` and paste in this folder's version.
5. Press **▶ Play**. The screen shows "Reaction Game / Press!".
6. Click the blue button to start, wait for the green LED, click again.

**Tip:** in Wokwi you can also press a button by clicking it and holding the mouse. Click quickly. Your reaction time includes how fast you click the mouse.

## How the code works

**State machine.** The variable `state` is always one of:

```
IDLE ──press──► WAITING ──random 1–4 s──► GO ──press──► RESULT ──press──► IDLE
                   │
                   └──press too early──► FALSE_START ──press──► IDLE
```

`loop()` runs a `switch (state)`. Each state only checks the things that matter to it. That keeps the logic simple even as the game grows.

**Debouncing.** A real button doesn't make one clean contact. It "bounces" on and off for a few milliseconds. Without handling it, one press could count as two. `buttonJustPressed()` reports the press **immediately** (so it doesn't slow down your measured time), then ignores changes for 50 ms.

**Timing.** The reaction time is `millis()` when you press, minus `millis()` when the LED came on. `millis()` counts milliseconds since the board started.

**Random wait.** `random(1000, 4001)` picks a number from 1000 to 4000. On the ESP32 this uses a hardware random number generator, so the wait is different every round.

## Troubleshooting

| Problem | Fix |
|---|---|
| `Adafruit_SSD1306.h: No such file` | Add `libraries.txt` exactly as provided |
| Button does nothing | Check the button is wired to `esp:4` and GND, and the code has `INPUT_PULLUP` |
| Game starts by itself or counts double presses | Increase `DEBOUNCE_MS` to 80 |
| Every round says "false start" | You're pressing during the wait. Only press once the LED is on |

## Ideas to extend it

- Add a buzzer that beeps at "GO" (test sound reactions vs light reactions)
- Two-player mode with two buttons: who's faster?
- Show the average of the last 5 rounds
- Save the best score in flash memory with the `Preferences` library, so it survives a restart

## What I learned (fill this in)

-
-
