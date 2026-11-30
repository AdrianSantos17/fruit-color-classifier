# Offline model replay

The supplied model is a fully connected 3–10–4 network using ReLU and linear output scores. Softmax is not needed for argmax; scores are not calibrated probabilities. The original 84 parameters and normalization constant are unchanged.

Rows are recorded labels, columns are predictions. Column order matches the firmware's LED mapping.

| Actual / predicted | Lemon | Carrot | Potato | Background | Total |
|---|---:|---:|---:|---:|---:|
| Lemon | 500 | 93 | 10 | 61 | 664 |
| Carrot | 90 | 491 | 31 | 52 | 664 |
| Potato | 90 | 60 | 511 | 4 | 665 |
| Background | 74 | 25 | 39 | 524 | 662 |

2026 correct / 2655 recorded examples = 76.31% agreement. This is descriptive, not a generalization estimate: there is no provenance for train/test membership. Sequential measurements may be strongly correlated. Incorrect predictions include confusion among vegetables and with the background class. Do not report the metric as independent test accuracy.

`python3 scripts/evaluate_model.py` regenerates the confusion counts using the firmware weights. A host C++ build of the exact inference header was also checked against Python for all 2,655 observations, with identical class predictions.
