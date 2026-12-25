import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "custom_components/pellet_hopper"))
from geometry import display_fill


class FillTest(unittest.TestCase):
    def test_rounding(self):
        for value, expected in [(0, 0), (42.49, 42), (42.5, 43), (99.9, 100), (100, 100)]:
            self.assertEqual(display_fill(value, None), expected)

    def test_jitter_and_real_changes(self):
        previous = None
        for value, expected in [(42.4, 42), (42.55, 42), (42.45, 42), (42.7, 43),
                                (42.48, 43), (42.3, 42), (95.1, 95), (0, 0)]:
            previous = display_fill(value, previous)
            self.assertEqual(previous, expected)
