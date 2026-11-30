# Wiring and acquisition

Pin assignment follows the original classification firmware. The capture sketch was changed from S0/S1/S2/S3/OUT = 4/5/6/7/8 to 8/9/10/11/12 so both sketches use the same wiring.

| Sensor pin | Arduino digital pin |
|---|---|
| S0 | D8 |
| S1 | D9 |
| S2 | D10 |
| S3 | D11 |
| OUT | D12 |
| VCC | Supply specified for your actual module |
| GND | Common ground |

If the module exposes OE, consult its documentation and enable output as required (often active low). Exact module and board voltage are unconfirmed; check logic and supply voltage compatibility first.

| Class index | Class | LED output | Suggested color in original sketch |
|---:|---|---|---|
| 0 | Lemon | D2 | Yellow |
| 1 | Carrot | D3 | Orange/red |
| 2 | Potato | D4 | White/green |
| 3 | Background/other | D5 | Blue |

Connect each LED anode to its digital output through a suitable current-limiting resistor (e.g. 330 Ω for a typical 5 V Arduino setup, subject to LED and board specifications); connect the cathode to ground. The firmware assumes active-high LEDs. Disconnect power before rewiring.

## Sensor protocol

S0=HIGH and S1=LOW select 20% scaling, as in the original code. S2/S3 select the color filter: LOW/LOW red, HIGH/HIGH green, LOW/HIGH blue. The sketches measure LOW pulse duration in microseconds with `pulseIn`. These are not conventional 0–255 RGB intensities. The original model divides each value by 2370. A 100 ms timeout is used per channel; zero-duration readings are rejected.

Capture and classifier retain the original per-channel delays (150 ms and 20 ms respectively). Keep lighting and object distance consistent; record capture conditions when collecting new data.
