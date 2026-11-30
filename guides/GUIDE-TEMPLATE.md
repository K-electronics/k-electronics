<!--
  HOW TO USE THIS TEMPLATE
  1. Copy this file to guides/NN-project-name/GUIDE.md (for example guides/01-esp32-temp-monitor/GUIDE.md).
  2. Replace every [BRACKETED] part. Delete these comment blocks when you're done.
  3. Put the project files (code, diagram.json, KiCad files) in a files/ folder next to the guide.
  4. Test the guide: follow it yourself from a blank Wokwi project, exactly as written.
     If you have to do anything the guide doesn't say, add it.

  WHO YOU ARE WRITING FOR
  A beginner who has never used Wokwi. Explain every step. Assume nothing.
  A guide people pay for has to save them time compared with free tutorials:
  clear steps, files that work first time, and answers to the problems they'll actually hit.
-->

# [Project name]: [one-line promise, e.g. "Build an ESP32 temperature alarm in 30 minutes, no hardware needed"]

**Level:** [Beginner / Intermediate]
**Time:** [about 30 minutes]
**Tools:** [Wokwi (free, in your browser) / KiCad (free) / LTspice (free)]
**Version:** [1.0], [month year]

![Finished project screenshot](images/hero.png)
<!-- A clear screenshot of the finished, working project. This is the first thing a buyer sees. -->

---

## 1. What it does

[Two or three sentences in plain language. What does the finished project do? Why would someone want it?]

**What you'll learn:**

- [Skill 1, e.g. reading a digital sensor]
- [Skill 2, e.g. drawing text on an OLED display]
- [Skill 3, e.g. timing with millis() instead of delay()]

**What's included:**

- [ ] This guide ([N] pages)
- [ ] `sketch.ino`: the complete, commented code
- [ ] `diagram.json`: the ready-wired circuit for Wokwi
- [ ] `libraries.txt`: the library list
- [ ] [A link to a working Wokwi project you can open with one click]

---

## 2. Parts

<!-- Even though everything is simulated, list the parts as if building it for real.
     Readers often want to build it later, and it teaches them the real names. -->

| Part | Quantity | What it does | Simulated in |
|---|---|---|---|
| [ESP32 DevKit C] | 1 | [The microcontroller that runs the code] | Wokwi |
| [DHT22 sensor] | 1 | [Measures temperature and humidity] | Wokwi |
| [ ] | | | |

**Want to build it for real later?** [Optional: rough real-world part names. No shop links or prices for now.]

---

## 3. Wiring

![Wiring diagram](images/wiring.png)
<!-- Screenshot of the Wokwi canvas with neat wires. -->

| From | To | Wire colour in diagram | Why |
|---|---|---|---|
| [DHT22 VCC] | [ESP32 3V3] | [Red] | [Power for the sensor] |
| [DHT22 Data] | [ESP32 GPIO 15] | [Green] | [Sensor sends readings on this pin] |
| [ ] | | | |

**Key idea:** [Explain one wiring concept a beginner might not know, e.g. why the LED needs a resistor and how to calculate it.]

---

## 4. Set it up step by step

1. [Open wokwi.com and start a new ESP32 project.]
2. [Replace the code in `sketch.ino` with the file from this guide.]
3. [Replace `diagram.json`.]
4. [Add `libraries.txt`.]
5. [Press Play.]

**You should see:** [Exactly what appears when it works, e.g. "24.0 C" on the OLED and a reading in the Serial Monitor every 2 seconds.]

![Working result](images/working.png)

---

## 5. Code walkthrough

<!-- Don't paste the whole file here. It's in the files. Show short pieces and explain them.
     Order: big picture first, then each part. -->

### The big picture

[3–5 bullet points: what happens in setup(), what happens in loop().]

### Part 1: [Name, e.g. "Settings at the top"]

```cpp
[short code snippet, 5–15 lines]
```

[Explain in plain language what it does and **why** it's written this way.]

### Part 2: [Name]

```cpp
[snippet]
```

[Explanation]

### Part 3: [Name]

```cpp
[snippet]
```

[Explanation]

---

## 6. Test it

| Test | How | Expected result |
|---|---|---|
| [Normal reading] | [Press Play and wait] | [Temperature shows on screen] |
| [Alarm on] | [Click the sensor, drag temperature above 30 °C] | [LED flashes, screen shows ALARM] |
| [Alarm off] | [Drag back below 28 °C] | [LED stops, screen shows OK] |

---

## 7. Troubleshooting

<!-- Collect real problems: ones you hit while building, and questions people ask under your videos.
     This section is what makes a paid guide worth more than a free tutorial. -->

| Problem | Likely cause | Fix |
|---|---|---|
| [Error message, quoted exactly] | [Why it happens] | [Exact steps to fix] |
| [Symptom, e.g. "screen stays blank"] | | |
| | | |

---

## 8. Take it further

- [Extension idea 1, with a hint on how]
- [Extension idea 2]
- [Extension idea 3]

---

## About

Made by [Your name], Ebaid Electronics. [Link to portfolio] · [Link to GitHub]

[Licence line, e.g. "You may use this code in your own projects. Please don't resell this guide."]

<!--
  BEFORE YOU PUBLISH: CHECKLIST
  [ ] Followed the guide myself from a blank project and it worked first time
  [ ] Every screenshot matches the current files
  [ ] All [BRACKETED] text replaced, all comment blocks deleted
  [ ] Spell-checked
  [ ] Exported to PDF (VS Code "Markdown PDF" extension, or paste into Google Docs and download as PDF)
  [ ] NOT listed for sale until you have a licence
-->
