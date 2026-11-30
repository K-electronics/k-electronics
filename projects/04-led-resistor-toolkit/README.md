# Project 04: LED Resistor Toolkit (Python + SPICE)

One question, "which resistor does my LED need?", answered three ways:

1. **By hand:** the formula
2. **In Python:** a calculator that picks a real, buyable resistor value (`led_calc.py`)
3. **In a simulator:** an LTspice netlist that checks the answer (`led_current.cir`)

**Why this project:** it shows the **services** side of the business. Python automation and simulation are two of the three things you want to offer clients later. And it checks the maths behind Projects 01, 02 and 03, so it ties the portfolio together.

## Files

| File | What it is | Why |
|---|---|---|
| `led_calc.py` | Command-line LED resistor calculator | Your first Python tool for the portfolio. Standard library only, nothing to install |
| `test_led_calc.py` | 13 automatic tests for the calculator | Proves the code is right. Clients and employers look for tests |
| `led_current.cir` | SPICE netlist: 5 V → 330 Ω → red LED | Opens in LTspice to check the calculator's answer |

---

## 1. The maths

```
R = (V_supply − V_LED) ÷ I_LED
```

For a red LED (about 2.0 V) on 5 V at 10 mA: (5 − 2) ÷ 0.010 = **300 Ω**. You can't buy 300 Ω in the standard E12 range, so round **up** to **330 Ω**. Rounding up means slightly less current, which is always the safe direction. Real current: 3 ÷ 330 = **9.09 mA**.

## 2. The Python calculator

Open a terminal in this folder and run:

```
python led_calc.py --supply 5 --color red
```

You'll get:

```
Exact resistor      : 300.0 ohm
Use (E12, rounded up): 330 ohm
Real current        : 9.09 mA
Resistor power      : 27.3 mW
Resistor rating     : 1/8 W or bigger
```

More examples:

```
python led_calc.py --supply 3.3 --vf 2.0 --current 6
python led_calc.py --supply 12 --color white --current 20
python led_calc.py --help
```

It also warns you when the supply is barely above the LED voltage (try `--supply 3.3 --color blue`). In that situation small differences between real LEDs change the current a lot.

### Run the tests

```
python -m unittest -v
```

All 13 should say `ok`. The tests check the cases from your other projects too: the 220 Ω in Project 01, and the 330 Ω and 1 kΩ in the KiCad plan.

## 3. Check it in LTspice

1. Install **LTspice** (free from Analog Devices' website).
2. **File → Open**, change the file type box to **Netlists**, and open `led_current.cir`.
3. Press **Run** (the running-man icon).
4. A plot window opens. In the netlist window, right-click → **Plot**, or add traces with **Plot Settings → Add Trace**: try `V(a)` (LED voltage) and `I(R1)` (current).
5. At V1 = 5 V you should see about **9.2 mA** and about **1.97 V** across the LED. That's within 1% of the calculator, which assumes exactly 2.0 V.

**What the graph shows:** below about 1.7 V almost no current flows (the LED is off). Above that the current rises in an almost straight line, because the resistor controls it. That "knee" is the most important thing to understand about diodes.

### Try it in Falstad too (no install)

Go to **falstad.com/circuit**, then Draw → add a voltage source (5 V), a resistor (330 Ω) and an LED in a loop. The animated dots show the current. Hover over the resistor to read it. It's great for a 30-second explainer video.

---

## What a client job version would look like

The same pattern (formula → tested Python tool → simulation check) works for real requests: "calculate resistor values for these 40 LEDs", "turn this spreadsheet of sensor readings into a report", "check my filter design in LTspice". Keep this project as the example you show them.

## What I learned (fill this in)

-
-
