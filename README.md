# Fruit & Vegetable Color Classifier

Embedded machine learning prototype for classifying lemon, carrot, potato and a background/other class using an Arduino-compatible board, an RGB color-frequency sensor (TCS3200/TCS230-style interface) and a small neural network written in C++.

Academic Computer Engineering project — UNAM, FES Aragón. Original code and recorded data supplied by Adrián Misael Santos Cardona. See [authorship and publication notes](docs/verification.md).

## Features

- Three RGB pulse-width inputs, acquired at 20% sensor frequency scaling.
- Embedded 3–10–4 multilayer neural network: ReLU hidden layer, linear output scores and argmax prediction.
- Four LED outputs and serial classification messages at 9600 baud.
- Separate firmware for data collection and a configurable Python serial capture tool.
- Original CSV recordings, reproducible offline evaluation and host-side tests.

The model performs inference on the microcontroller without a PC or an external ML library. It is not a camera-based fruit detector; it distinguishes four predefined classes from measured color pulses.

## Architecture

```mermaid
flowchart LR
    A[RGB sensor] --> B[Pulse widths R G B]
    B --> C[Divide by 2370]
    C --> D[Hidden layer: 10 ReLU units]
    D --> E[4 output scores]
    E --> F[Argmax]
    F --> G[LED and serial output]
```

## Hardware

Arduino-compatible board with digital pins 2–12, TCS3200/TCS230-style sensor, four LEDs, four current-limiting resistors, breadboard and jumper wires. The exact board and module model are not documented in the original files. Verify voltage compatibility and module pinout before wiring. See [wiring](docs/wiring.md).

## Run the classifier

1. Open `firmware/fruit_classifier/fruit_classifier.ino` in Arduino IDE. Keep `model.h` in the same directory.
2. Select your actual board and serial port, verify the sketch, and upload it.
3. Wire the sensor and LEDs as shown in the wiring guide.
4. Open Serial Monitor at **9600 baud**. Present one of the known objects at a consistent distance and illumination.

If a pulse times out, the firmware turns all class LEDs off and reports an invalid reading rather than predicting from zeros.

## Collect new readings

Upload `firmware/capture_rgb/capture_rgb.ino` instead of the classifier (same sensor pins). It emits CSV rows for approximately five minutes after reset. Close Serial Monitor before opening the port in Python.

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
python scripts/capture_rgb.py --port /dev/ttyACM0 --output captures/limon.csv
```

Use your actual device path (`/dev/ttyUSB0`, `COM3`, etc.). Reset the board after the capture tool opens if it does not reset automatically. The script does not overwrite an existing CSV. New captures are ignored by Git. See [data notes](data/README.md).

## Model and evaluation

The original embedded weights are preserved in `model.h`. Architecture: 3 input values, 10 hidden units, 4 output scores, 84 trainable parameters (30 + 10 + 40 + 4). Class order: lemon, carrot, potato, background/other (`basura`). The original training script and train/test split were not supplied.

| Recorded class | Readings | Correct predictions |
|---|---:|---:|
| Lemon | 664 | 500 |
| Carrot | 664 | 491 |
| Potato | 665 | 511 |
| Background/other | 662 | 524 |
| Total | 2,655 | 2,026 |

**Recorded-data agreement: 76.31%.** This is a replay of supplied recordings, not an independent test-set accuracy or a measured real-world hardware result. See [evaluation details](docs/evaluation.md).

```bash
python3 scripts/evaluate_model.py
python3 -m unittest discover -s tests -v
```

The evaluation uses only Python's standard library. To check the actual C++ inference routine on a computer with a C++ compiler:

```bash
g++ -std=c++11 tests/replay_firmware.cpp -o /tmp/fruit-replay
printf '95 121 131\n' | /tmp/fruit-replay
```

Expected output: `0` (lemon). This is a host check, not an Arduino firmware build.

## Repository layout

```text
firmware/fruit_classifier/  # inference sketch and original model weights
firmware/capture_rgb/       # RGB data acquisition sketch
data/raw/                   # original recorded CSVs
scripts/                    # serial capture and offline model evaluation
tests/                      # Python and C++ host tests
docs/                       # wiring, evaluation and verification
```

## Limitations and next steps

Color alone is sensitive to lighting, distance, surface variation and similar-colored objects. The background class represents recorded examples, not reliable open-set detection. There is no independent validation session, calibrated confidence threshold or original training pipeline in this archive. For future work, collect independent sessions with different physical specimens, record acquisition conditions, train on separate sessions and evaluate on held-out specimens.

No hardware photo or live demonstration is included; add your own photos/video when available. Do not publish data or code without confirming the relevant authorship and redistribution permissions.
