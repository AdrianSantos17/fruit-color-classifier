import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'scripts'))
from evaluate_model import evaluate, load_model, predict
from capture_rgb import parse_line


class ModelTests(unittest.TestCase):
    def test_recorded_predictions(self):
        self.assertEqual(evaluate(), [[500,93,10,61],[90,491,31,52],[90,60,511,4],[74,25,39,524]])

    def test_sample(self):
        self.assertEqual(predict((95,121,131),load_model()),0)

    def test_serial_parser(self):
        self.assertEqual(parse_line('95,121,131'),(95,121,131))
        for line in ['R,G,B','FIN','0,4,7','-1,2,3','1,2','1,x,3','1,2,100001']:
            self.assertIsNone(parse_line(line))


if __name__ == '__main__':
    unittest.main()
