# Video script: Why your LED needs a resistor (about 60 seconds)

**Type:** explainer. Explainers get saved and shared, and they show you understand the theory, not just the code.
**Project:** `projects/04-led-resistor-toolkit/`
**Tools on screen:** Falstad (falstad.com/circuit), the Python calculator, LTspice

## Before you record

- [ ] Falstad open with 5 V source → 330 Ω → LED, current dots visible
- [ ] Terminal open in `projects/04-led-resistor-toolkit/`, font size large
- [ ] LTspice with `led_current.cir` already run, showing the current plot

## Script

| Time | On screen | You say |
|---|---|---|
| **0–4 s** | Falstad: delete the resistor, LED shown with huge current | "Connect an LED straight to 5 volts and it's dead. Here's why." |
| **4–15 s** | Falstad: put the 330 Ω back, dots slow down | "An LED doesn't limit its own current. The resistor does. Whatever voltage the LED doesn't use, about 3 volts here, ends up across the resistor." |
| **15–25 s** | Write the formula on screen | "So R equals supply minus LED voltage, divided by the current you want. 5 minus 2, over 10 milliamps: 300 ohms." |
| **25–38 s** | Terminal: `python led_calc.py --supply 5 --color red` | "You can't buy 300 ohms, so I wrote a little Python tool. It rounds up to a real value, 330, and works out the actual current and power." |
| **38–52 s** | LTspice plot of current vs supply voltage | "Then I checked it in LTspice. Almost nothing flows until about 1.7 volts, then the resistor takes over. At 5 volts: 9.2 milliamps. Matches." |
| **52–60 s** | All three side by side | "Maths, code, simulation: same answer. Calculator's free on my GitHub." |

## On-screen text

- 0 s: **"Why LEDs die 💀"**
- 15 s: **"R = (Vs − Vf) ÷ I"**
- 25 s: **"300 Ω → 330 Ω (E12)"**
- 52 s: **"Maths = Code = Sim ✓"**

## Caption

> Why every LED needs a resistor, checked three ways: by hand, with a Python tool I wrote, and in LTspice. Free tool on GitHub.
> #electronics #ltspice #python #engineeringstudent #electricalengineering

## Tracking (fill in after 48 hours)

| Platform | Date | Views | Likes | Comments | Saves/shares | Notes |
|---|---|---|---|---|---|---|
| | | | | | | |
