"""
LED resistor calculator
K-Electronics, project 04

Works out which resistor an LED needs, picks the nearest standard (E12) value
that is safe, and tells you the real current and the resistor's power rating.

Usage examples (run in a terminal, from this folder):
    python led_calc.py --supply 5 --color red
    python led_calc.py --supply 3.3 --vf 2.0 --current 6
    python led_calc.py --supply 12 --color white --current 20

Only uses Python's standard library, so there is nothing to install.
"""

import argparse
import math

# Typical forward voltages (volts). Real LEDs vary, so check the datasheet when it matters.
TYPICAL_VF = {
    "red": 2.0,
    "yellow": 2.1,
    "green": 2.1,   # older yellow-green LEDs; bright "true green" LEDs are closer to 3.0 V
    "blue": 3.2,
    "white": 3.2,
}

# The E12 series: the 12 standard resistor values per decade (x1, x10, x100, ...).
E12 = [1.0, 1.2, 1.5, 1.8, 2.2, 2.7, 3.3, 3.9, 4.7, 5.6, 6.8, 8.2]

# Common resistor power ratings in watts.
POWER_RATINGS = [0.125, 0.25, 0.5, 1.0, 2.0, 5.0]


def ideal_resistance(supply_v, led_vf, current_a):
    """R = (V_supply - V_LED) / I. Returns ohms."""
    if current_a <= 0:
        raise ValueError("Current must be greater than 0.")
    if supply_v <= led_vf:
        raise ValueError(
            f"Supply ({supply_v} V) must be higher than the LED voltage ({led_vf} V), "
            "otherwise the LED won't light."
        )
    return (supply_v - led_vf) / current_a


def next_e12_up(resistance):
    """Smallest E12 value that is >= resistance.

    Rounding UP is the safe choice: a bigger resistor means slightly less
    current, never more than you asked for.
    """
    if resistance <= 0:
        raise ValueError("Resistance must be greater than 0.")
    decade = 10 ** math.floor(math.log10(resistance))
    for base in E12 + [10.0]:
        value = round(base * decade, 10)  # round() avoids float errors like 329.99999
        if value >= resistance * (1 - 1e-9):
            return value
    raise AssertionError("unreachable")


def led_current(supply_v, led_vf, resistance):
    """Actual current (amps) with a given resistor."""
    return (supply_v - led_vf) / resistance


def resistor_power(current_a, resistance):
    """Power the resistor turns into heat: P = I^2 x R. Returns watts."""
    return current_a ** 2 * resistance


def suggest_power_rating(power_w, safety_factor=2.0):
    """Smallest standard rating that is at least safety_factor x the real power."""
    needed = power_w * safety_factor
    for rating in POWER_RATINGS:
        if rating >= needed:
            return rating
    raise ValueError(f"Needs more than {POWER_RATINGS[-1]} W. Rethink the circuit.")


def calculate(supply_v, led_vf, current_ma):
    """Run the full calculation and return the results as a dictionary."""
    target_a = current_ma / 1000
    r_ideal = ideal_resistance(supply_v, led_vf, target_a)
    r_std = next_e12_up(r_ideal)
    i_actual = led_current(supply_v, led_vf, r_std)
    p = resistor_power(i_actual, r_std)
    return {
        "r_ideal": r_ideal,
        "r_standard": r_std,
        "current_ma": i_actual * 1000,
        "power_mw": p * 1000,
        "rating_w": suggest_power_rating(p),
    }


def format_ohms(r):
    if r >= 1_000_000:
        return f"{r / 1_000_000:g} Mohm"
    if r >= 1000:
        return f"{r / 1000:g} kohm"
    return f"{r:g} ohm"


def format_watts(w):
    names = {0.125: "1/8 W", 0.25: "1/4 W", 0.5: "1/2 W"}
    return names.get(w, f"{w:g} W")


def main():
    parser = argparse.ArgumentParser(description="Calculate the resistor for an LED.")
    parser.add_argument("--supply", type=float, required=True, help="supply voltage in volts, e.g. 5")
    parser.add_argument("--color", choices=sorted(TYPICAL_VF), help="use a typical forward voltage for this colour")
    parser.add_argument("--vf", type=float, help="LED forward voltage in volts (overrides --color)")
    parser.add_argument("--current", type=float, default=10, help="target LED current in mA (default 10)")
    args = parser.parse_args()

    if args.vf is not None:
        vf = args.vf
    elif args.color:
        vf = TYPICAL_VF[args.color]
    else:
        parser.error("give either --color or --vf")

    try:
        result = calculate(args.supply, vf, args.current)
    except ValueError as err:
        parser.error(str(err))

    print(f"Supply voltage      : {args.supply:g} V")
    print(f"LED forward voltage : {vf:g} V")
    print(f"Target current      : {args.current:g} mA")
    print("-" * 40)
    print(f"Exact resistor      : {result['r_ideal']:.1f} ohm")
    print(f"Use (E12, rounded up): {format_ohms(result['r_standard'])}")
    print(f"Real current        : {result['current_ma']:.2f} mA")
    print(f"Resistor power      : {result['power_mw']:.1f} mW")
    print(f"Resistor rating     : {format_watts(result['rating_w'])} or bigger")

    headroom = args.supply - vf
    if headroom < 1.0:
        print()
        print(f"WARNING: only {headroom:.2f} V is left across the resistor.")
        print("Real LEDs vary by a few tenths of a volt, so the current could be far from")
        print("the target. Use a higher supply voltage if you can.")


if __name__ == "__main__":
    main()
