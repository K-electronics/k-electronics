# Project 05: Traffic Light with Pedestrian Button

A road crossing, simulated on an ESP32. Cars normally have green. When someone presses the **Cross** button, the cars get yellow, then red, and the pedestrians get a walk light. The walk light flashes to warn it's ending, then the cars get green again.

**Status:** code and circuit written, not yet run in Wokwi. Run it, then change this line to "Complete".

**Why this project:** every viewer has waited at a crossing, so it's easy to film and explain. It also teaches something real: a traffic light is a safety system, so the order of the lights and the gaps between them matter.

## Files

| File | What it is |
|---|---|
| `sketch.ino` | The program |
| `diagram.json` | The circuit for Wokwi |

No `libraries.txt` this time: it only uses LEDs and a button, which need no extra libraries.

## Parts and wiring

| Part | Connected to | Why |
|---|---|---|
| ESP32 DevKit C | — | Runs the program |
| Car red LED + 220 Ω | GPIO 25 → resistor → LED → GND | Cars stop |
| Car yellow LED + 220 Ω | GPIO 26 → resistor → LED → GND | Cars get ready to stop |
| Car green LED + 220 Ω | GPIO 27 → resistor → LED → GND | Cars go |
| Pedestrian red LED + 220 Ω | GPIO 32 → resistor → LED → GND | Don't cross |
| Pedestrian green LED + 220 Ω | GPIO 33 → resistor → LED → GND | Walk |
| Pushbutton "Cross" | One side → GPIO 4, other side → GND | Request to cross |

Each LED needs its own resistor: see Project 04. A 220 Ω resistor on 3.3 V gives about 6 mA, bright enough in Wokwi and safe for the ESP32 pin.

The button works like Project 03: `INPUT_PULLUP` holds the pin HIGH, and pressing the button pulls it LOW.

## How to run it on wokwi.com

1. wokwi.com → new **ESP32** project.
2. Replace `sketch.ino` with this folder's `sketch.ino`.
3. Replace `diagram.json` with this folder's `diagram.json`.
4. Press **▶ Play**. Car green and pedestrian red come on.
5. Click the blue **Cross** button. Watch the sequence, and the Serial Monitor at the bottom.

## The sequence

```
CARS GREEN ──button pressed + at least 5 s of green──► CARS YELLOW (2 s)
     ▲                                                     │
     │                                                     ▼
ALL RED (1 s) ◄── WALK flashing (3 s) ◄── WALK (5 s) ◄── ALL RED (1 s)
```

| State | Car lights | Pedestrian lights |
|---|---|---|
| Cars green | Green | Red |
| Cars yellow | Yellow | Red |
| All red | Red | Red |
| Walk | Red | Green |
| Walk flashing | Red | Green, flashing |
| All red | Red | Red |

## Design decisions

- **The "all red" gap.** For one second, everyone has red. Real crossings do this so a car that just ran the yellow is clear before people step out.
- **Minimum green for cars.** The cars always get at least 5 seconds of green, so someone pressing the button again and again can't stop the traffic.
- **The press is remembered.** You don't have to hold the button. One press sets `walkRequested`, and the light changes as soon as it's safe. Pressing while people are already crossing does nothing.
- **No `delay()`.** The program checks the time with `millis()`, like Projects 01 and 03, so it never misses a button press.

## Ideas to extend it

- A buzzer that ticks during the walk light, faster while it flashes (like real crossings, for people who can't see the light)
- A countdown on an OLED or a 7-segment display: "Walk: 5, 4, 3…"
- A night mode: flashing yellow for cars, after a set time with no button press
- A second traffic light for a crossroads

## What I learned (fill this in)

-
-
