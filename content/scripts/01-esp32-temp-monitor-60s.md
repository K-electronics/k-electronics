# Video script: ESP32 Temperature Monitor (about 60 seconds)

**Format:** vertical 9:16 (Shorts, Reels, TikTok) or horizontal 16:9 (YouTube). Screen recording with your voice over it.
**Record with:** OBS Studio (free). Use a **1080 × 1920** canvas for vertical, or crop afterwards.
**Edit with:** CapCut or DaVinci Resolve (both have free versions), or skip editing and record in one take.

## Before you record

- [ ] Project saved on Wokwi, layout tidy, wires neat
- [ ] Browser zoomed in (Ctrl and +) so the code and circuit are readable on a phone
- [ ] Close other tabs and notifications
- [ ] DHT22 set back to 24 °C
- [ ] Read the script out loud twice before recording

---

## Script

Timings are a guide. Speak naturally. About 140 words total.

| Time | On screen | You say |
|---|---|---|
| **0–3 s** | Close-up of the red LED flashing, OLED showing `!! ALARM` | "This ESP32 just warned me it's too hot, and I didn't buy a single part." |
| **3–10 s** | Zoom out to the full Wokwi canvas | "It's all simulated in Wokwi, free, in the browser. An ESP32, a DHT22 temperature sensor, an OLED screen and one LED." |
| **10–22 s** | Hover the mouse over each wire as you mention it | "The sensor talks on pin 15. The screen uses I2C, two wires on pins 21 and 22. The LED goes through a 220 ohm resistor so it doesn't burn out." |
| **22–35 s** | Scroll slowly through `sketch.ino`, stopping on the `millis()` lines | "Every two seconds the code reads the sensor and updates the screen. No delay function, so the LED can flash at the same time." |
| **35–50 s** | Press Play. Click the sensor, drag temperature from 24 to 32 °C. LED starts flashing. | "Watch: I'll heat it up. Thirty-two degrees, and the alarm kicks in." |
| **50–55 s** | Drag back down to 27 °C. LED stops. | "Cool it down and it switches off at 28, not 30, so it doesn't flicker on and off." |
| **55–60 s** | Back to the flashing LED, or your portfolio page | "Code and circuit are on my GitHub. Follow for the next build." |

---

## On-screen text (add in editing)

- 0 s: **"No hardware. $0."**
- 10 s: **"Pin 15 = sensor · 21/22 = screen"**
- 22 s: **"millis() > delay()"**
- 35 s: **"Alarm at 30 °C"**
- 55 s: **"Code on GitHub ↓"**

## Caption / description

> ESP32 temperature alarm, built 100% in a free browser simulator (Wokwi). DHT22 sensor + OLED + LED alarm with hysteresis. Code and diagram on my GitHub (link in bio).
> #esp32 #arduino #electronics #wokwi #engineeringstudent #embedded

## After posting: track it

Write the numbers here after 48 hours. You'll compare these in Week 2.

| Platform | Date posted | Views (48 h) | Likes | Comments | Saves/shares | Notes |
|---|---|---|---|---|---|---|
| | | | | | | |
| | | | | | | |

**Tip:** comments asking "how did you…?" or "can you do X?" are worth more than views. They tell you what people would pay a guide for.
