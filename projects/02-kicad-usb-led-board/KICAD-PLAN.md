# Project 02: USB-C Powered LED Board (KiCad starter plan)

This is a plan, not a finished design. **You** draw the schematic and the PCB in KiCad. No KiCad files are included on purpose: you learn KiCad by making them, and files nobody has checked would only give you someone else's mistakes.

## What the board does

You plug in a USB-C cable (phone charger or laptop) and it powers:

- a green **power LED** that shows the board is on
- three red **LEDs** that switch on together with a slide switch

It's about 40 × 25 mm, with 2 copper layers.

## Why this board first (and not the ESP32 sensor breakout)

| | USB LED board | ESP32 sensor breakout |
|---|---|---|
| Number of parts | ~12 | ~25+ |
| New ideas to learn | Schematic, footprints, routing, ground pour, USB-C power basics | All of those, plus a voltage regulator, decoupling, ESP32 module rules, antenna keep-out |
| Time for a beginner | 1–2 days | 1–2 weeks |

Finish this one first. Your **third** board can be the ESP32 sensor breakout, using the same skills.

---

## The circuit, in words

```
USB-C VBUS ──► Fuse (F1) ──► Switch (SW1) ──► 330 Ω ──► Red LED ──► GND   (×3, in parallel)
               │
               └──► 1 kΩ ──► Green LED ──► GND        (power LED, always on)

USB-C CC1 ──► 5.1 kΩ ──► GND
USB-C CC2 ──► 5.1 kΩ ──► GND
10 µF capacitor between +5V and GND near the connector
```

**Why the two 5.1 kΩ resistors on CC1 and CC2?** A USB-C charger stays at 0 V until it sees these resistors. They tell it "a device is plugged in, send me 5 V". Forgetting them is the number one USB-C beginner mistake: the board looks fine but never powers on with a USB-C to USB-C cable. Each CC pin needs **its own** resistor. Don't share one between them.

**Why the fuse?** If you ever short +5V to GND, the polyfuse (resettable fuse) heats up and cuts the current instead of damaging the charger or the laptop port.

---

## Parts list (bill of materials)

| Ref | Part | Value | KiCad symbol (search for this) | Footprint (suggestion) |
|---|---|---|---|---|
| J1 | USB-C receptacle, power-only | — | Search `USB_C` in the symbol chooser and pick a **power-only** receptacle | Use the footprint linked to that symbol, or pick one from the `Connector_USB` library that matches the part number |
| F1 | Polyfuse (PTC resettable fuse) | 500 mA hold | `Polyfuse` | `Fuse:Fuse_1206_3216Metric` |
| C1 | Capacitor | 10 µF, 10 V or higher | `C` | `Capacitor_SMD:C_0805_2012Metric` |
| R1, R2 | Resistor (CC pull-downs) | 5.1 kΩ | `R` | `Resistor_SMD:R_0805_2012Metric` |
| R3 | Resistor (power LED) | 1 kΩ | `R` | `Resistor_SMD:R_0805_2012Metric` |
| R4, R5, R6 | Resistors (red LEDs) | 330 Ω | `R` | `Resistor_SMD:R_0805_2012Metric` |
| D1 | LED, green | — | `LED` | `LED_SMD:LED_0805_2012Metric` |
| D2, D3, D4 | LED, red | — | `LED` | `LED_SMD:LED_0805_2012Metric` |
| SW1 | Slide switch, SPDT | — | Search `SW_SPDT` | Pick one from the `Button_Switch_SMD` or `Button_Switch_THT` library |
| H1–H4 | Mounting holes | M2 or M3 | `MountingHole` | `MountingHole:MountingHole_3.2mm_M3` |
| TP1, TP2 | Test points (+5V, GND) | — | `TestPoint` | Any from the `TestPoint` library |

Footprint names change slightly between KiCad versions. If one isn't found, search for the size (for example `0805`) in the footprint chooser.

### Check the resistor values yourself

LED resistor formula: **R = (V_supply − V_LED) ÷ I_LED**

| LED | V_supply | V_LED (typical) | Target current | R calculated | Use |
|---|---|---|---|---|---|
| Red | 5 V | 2.0 V | 10 mA | (5 − 2) ÷ 0.010 = 300 Ω | 330 Ω (next standard value up) → ≈ 9 mA |
| Green (power) | 5 V | 2.1 V | ~3 mA (just an indicator) | (5 − 2.1) ÷ 0.003 ≈ 967 Ω | 1 kΩ → ≈ 2.9 mA |

Bonus: build this LED and resistor circuit in **Falstad** or **LTspice** and check the current matches. That's a free extra video ("I checked my PCB maths in a simulator").

---

## Steps

### Step 0: Install and learn (Week 1)

- [ ] Install **KiCad 8 or newer** from kicad.org (free).
- [ ] Follow the official **"Getting Started in KiCad"** tutorial in the KiCad documentation from start to finish. It walks you through a small board. Don't skip it. Everything below assumes you've done it once.
- [ ] Learn the main shortcuts: `A` add symbol, `W` wire, `M` move, `R` rotate, `E` edit properties, `X` route track (in the PCB editor).

### Step 1: Create the project

- [ ] KiCad → **File → New Project**. Save it in this folder: `projects/02-kicad-usb-led-board/`, named `usb-led-board`.
- [ ] This creates `usb-led-board.kicad_pro`, `.kicad_sch` (schematic) and `.kicad_pcb` (board).

### Step 2: Draw the schematic

- [ ] Open the schematic editor. Place every part from the parts list.
- [ ] Add power symbols: `+5V` and `GND` (from the `power` library).
- [ ] Wire it as in "The circuit, in words" above. Use **net labels** to keep it tidy.
- [ ] Connect any unused USB-C pins (such as shield) as the part datasheet recommends. Shield is usually connected to GND.
- [ ] Add a **PWR_FLAG** symbol on the +5V net and on the GND net.
      *Why:* without it, the electrical rules check (ERC) complains "power input not driven", because KiCad doesn't know the USB connector supplies power.
- [ ] **Annotate** (Tools → Annotate Schematic) so every part gets a number: R1, R2, …
- [ ] Run **ERC** (Inspect → Electrical Rules Checker). Fix every error. Read every warning.
- [ ] Assign footprints (Tools → Assign Footprints) using the table above.

### Step 3: Set up the board

- [ ] Open the PCB editor. **Tools → Update PCB from Schematic** (F8). All footprints appear in a pile, linked by thin lines (the "ratsnest").
- [ ] **File → Board Setup → Design Rules → Constraints.** Beginner-safe values:
  - minimum track width: 0.25 mm
  - minimum clearance: 0.2 mm
  - minimum via: 0.6 mm diameter, 0.3 mm hole
- [ ] Add a **net class** called `Power` with 0.5 mm track width, and assign `+5V` and `GND` to it.
- [ ] Draw the board outline on the **Edge.Cuts** layer: a 40 × 25 mm rectangle with rounded corners.

### Step 4: Place the parts

- [ ] USB-C connector on one short edge, with its opening flush with the board edge.
- [ ] Fuse and capacitor right next to the connector.
- [ ] Switch near the connector, so it's easy to reach.
- [ ] The three red LEDs in a neat row, each with its resistor next to it.
- [ ] Power LED and R3 near the connector.
- [ ] Mounting holes in the four corners, 3 mm in from the edges.
- [ ] Rule of thumb: place for short, straight connections first. Make it pretty second.

### Step 5: Route the tracks

- [ ] Route the +5V tracks first (0.5 mm), then the LED tracks.
- [ ] Don't route GND yet. The copper pour does that.
- [ ] Avoid 90° corners. Use 45° bends (KiCad does this by default).

### Step 6: Ground pour

- [ ] Draw a **filled zone** on `B.Cu` (the back copper layer) covering the whole board, assigned to the `GND` net.
- [ ] Do the same on `F.Cu`.
- [ ] Press `B` to fill the zones.
- [ ] Add a few **vias** connecting the front and back GND pours, especially near the connector.

### Step 7: Check everything

- [ ] Run **DRC** (Inspect → Design Rules Checker). Fix every error until it shows 0 errors and 0 unconnected items.
- [ ] Open the **3D Viewer** (View → 3D Viewer). Check the USB-C connector faces outward and nothing overlaps.
- [ ] Check the silkscreen: part labels readable, none sitting on pads. Add your name, a version (`v1.0`) and the year.

### Step 8: Export and document (portfolio material)

- [ ] Export a PDF of the schematic (File → Plot).
- [ ] Take screenshots: schematic, PCB layout, 3D view (front and back). Save them in `projects/02-kicad-usb-led-board/screenshots/`.
- [ ] Optional: generate **Gerber files** (File → Fabrication Outputs). This is the format a factory uses. You don't need to order anything. Learning to make Gerbers is a skill clients pay for. Open them in KiCad's **Gerber Viewer** to check them.
- [ ] Write a `README.md` in this folder: what the board does, a screenshot, what you learned, what you'd change in v2.
- [ ] Commit to git.

---

## Common beginner mistakes to check for

- [ ] Missing CC resistors, or one resistor shared between CC1 and CC2
- [ ] Footprint doesn't match the real part (always compare with the datasheet drawing)
- [ ] LEDs placed backwards: check the cathode marking on the footprint matches the schematic
- [ ] Forgot to fill zones before running DRC (press `B`)
- [ ] USB-C connector not at the board edge, so the plug can't go in
- [ ] Tracks too thin for power (use 0.5 mm for 5 V)

## Next board (week 4 or after the break)

**ESP32 sensor breakout:** ESP32-C3 or ESP32-S3 module + 3.3 V regulator + USB-C + a header for the DHT22 + I2C header for the OLED. It's the real-hardware version of Project 01, which ties the Wokwi and KiCad sides of your portfolio together.
