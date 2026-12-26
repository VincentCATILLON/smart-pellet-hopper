import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "custom_components/pellet_hopper"))
from geometry import HopperVolumes, display_fill, display_volume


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


class VolumeTest(unittest.TestCase):
    def test_jitter_consumption_and_refill(self):
        previous = None
        for reading, expected in [(27.77, 27.77), (27.64, 27.77), (27.89, 27.77),
                                  (27.52, 27.77), (27.38, 27.77), (27.37, 27.37),
                                  (47.63, 47.63), (48.03, 48.03)]:
            previous = display_volume(HopperVolumes(74, 74 - reading, reading), previous)
            self.assertEqual(previous, expected)

    def test_limits_small_hoppers_and_recovery(self):
        self.assertEqual(display_volume(HopperVolumes(74, 74, 0), 0.13), 0)
        self.assertEqual(display_volume(HopperVolumes(74, 0, 74), 73.85), 74)
        self.assertEqual(display_volume(HopperVolumes(10, 4.9, 5.1), 5), 5.1)
        self.assertEqual(display_volume(HopperVolumes(74, 46.234, 27.766), None), 27.77)
