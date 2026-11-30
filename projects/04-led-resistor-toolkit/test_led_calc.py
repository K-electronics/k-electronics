"""
Tests for led_calc.py. Run from this folder with:
    python -m unittest -v

A test is a small program that checks your code gives the answer you worked out by hand.
If you change led_calc.py later, run the tests again to make sure nothing broke.
"""

import unittest

from led_calc import (
    calculate,
    ideal_resistance,
    led_current,
    next_e12_up,
    resistor_power,
    suggest_power_rating,
)


class TestIdealResistance(unittest.TestCase):
    def test_red_led_on_5v(self):
        # (5 - 2) / 0.010 = 300 ohms
        self.assertAlmostEqual(ideal_resistance(5, 2.0, 0.010), 300)

    def test_supply_too_low(self):
        with self.assertRaises(ValueError):
            ideal_resistance(2.0, 3.2, 0.010)

    def test_zero_current(self):
        with self.assertRaises(ValueError):
            ideal_resistance(5, 2.0, 0)


class TestE12(unittest.TestCase):
    def test_rounds_up(self):
        self.assertEqual(next_e12_up(300), 330)

    def test_exact_value_stays(self):
        self.assertEqual(next_e12_up(220), 220)
        self.assertEqual(next_e12_up(1000), 1000)

    def test_crosses_decade(self):
        # 9.1k is above 8.2k, so the next value is 10k
        self.assertEqual(next_e12_up(9100), 10000)

    def test_small_values(self):
        self.assertEqual(next_e12_up(4.5), 4.7)

    def test_matches_kicad_plan(self):
        # Power LED in KICAD-PLAN.md: (5 - 2.1) / 0.003 = 966.7 -> 1k
        self.assertEqual(next_e12_up(966.7), 1000)


class TestPower(unittest.TestCase):
    def test_current(self):
        self.assertAlmostEqual(led_current(5, 2.0, 330), 3 / 330)

    def test_power(self):
        # 10 mA through 330 ohms = 0.01^2 * 330 = 33 mW
        self.assertAlmostEqual(resistor_power(0.010, 330), 0.033)

    def test_rating_has_margin(self):
        self.assertEqual(suggest_power_rating(0.033), 0.125)   # 66 mW needed
        self.assertEqual(suggest_power_rating(0.100), 0.25)    # 200 mW needed
        self.assertEqual(suggest_power_rating(0.200), 0.5)     # 400 mW needed


class TestCalculate(unittest.TestCase):
    def test_project_01_led(self):
        # Project 01: 3.3 V pin, red LED, aim for 6 mA -> 216.7 ohm -> 220 ohm -> about 5.9 mA
        result = calculate(3.3, 2.0, 6)
        self.assertEqual(result["r_standard"], 220)
        self.assertAlmostEqual(result["current_ma"], 1.3 / 220 * 1000)

    def test_kicad_board_red_led(self):
        result = calculate(5, 2.0, 10)
        self.assertEqual(result["r_standard"], 330)
        self.assertAlmostEqual(result["current_ma"], 9.09, places=2)
        self.assertEqual(result["rating_w"], 0.125)


if __name__ == "__main__":
    unittest.main()
