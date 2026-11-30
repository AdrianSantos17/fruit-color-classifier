"""Replay the recorded RGB pulse widths through the original embedded model.
No retraining or independent holdout is performed.
"""
import csv
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CLASSES = ('limon', 'zanahoria', 'papa', 'basura')


def load_model():
    text = (ROOT / 'firmware/fruit_classifier/model.h').read_text()
    scale = float(re.search(r'ESCALADOR\s*=\s*([\d.]+)', text)[1])
    def values(name, expected):
        match = re.search(r'const float '+name+r'[^=]*=\s*\{(.*?)\};', text, re.S)
        result = [float(x) for x in re.findall(r'-?\d+\.\d+', match[1])]
        if len(result) != expected:
            raise ValueError(f'Unexpected parameter count: {name}')
        return result
    w1 = values('w1', 30)
    w2 = values('w2', 40)
    return scale, [w1[i:i+10] for i in range(0,30,10)], values('b1',10), [w2[i:i+4] for i in range(0,40,4)], values('b2',4)


def predict(row, model):
    scale, w1, b1, w2, b2 = model
    x = [v/scale for v in row]
    h = [max(0, b1[i]+sum(x[j]*w1[j][i] for j in range(3))) for i in range(10)]
    scores = [b2[i]+sum(h[j]*w2[j][i] for j in range(10)) for i in range(4)]
    return max(range(4), key=scores.__getitem__)


def readings(path):
    with path.open(newline='', encoding='utf-8-sig') as f:
        for n, row in enumerate(csv.reader(f), 1):
            if row in (['Red','Green','Blue'], ['R','G','B']):
                continue
            if len(row) != 3:
                raise ValueError(f'{path.name}:{n}: expected three columns')
            values = tuple(int(x) for x in row)
            if not all(0 < x <= 100000 for x in values):
                raise ValueError(f'{path.name}:{n}: invalid reading')
            yield values


def evaluate():
    model = load_model()
    matrix = [[0]*4 for _ in CLASSES]
    for i, label in enumerate(CLASSES):
        for row in readings(ROOT/'data/raw'/f'lecturas_{label}.csv'):
            matrix[i][predict(row, model)] += 1
    return matrix


if __name__ == '__main__':
    matrix = evaluate()
    total = sum(map(sum,matrix))
    correct = sum(matrix[i][i] for i in range(4))
    print('Actual / predicted:', ', '.join(CLASSES))
    for label, row in zip(CLASSES,matrix):
        print(label, row)
    print(f'Recorded-data agreement: {correct}/{total} = {correct/total:.2%}')
