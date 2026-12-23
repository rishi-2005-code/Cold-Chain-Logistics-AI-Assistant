import unittest
from excursion_metrics import excursion_seconds

class ExcursionTests(unittest.TestCase):
    def test_threshold_boundaries(self):
        self.assertEqual(excursion_seconds([(0,2),(10,6)],2,6,20),(0,0))
    def test_opposite_sides(self):
        self.assertEqual(excursion_seconds([(0,1),(10,7)],2,6,20),(0,10))
    def test_gap(self):
        self.assertEqual(excursion_seconds([(0,8),(50,8)],2,6,20),(0,50))
    def test_duplicates(self):
        with self.assertRaises(ValueError):
            excursion_seconds([(0,3),(0,4)],2,6,20)
    def test_invalid_reading(self):
        with self.assertRaises(ValueError):
            excursion_seconds([(0,float("nan"))],2,6,20)

if __name__ == "__main__":
    unittest.main()
