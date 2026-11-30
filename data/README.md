# Dataset

The four files under `raw/` are the original CSV files supplied with the project, preserved byte-for-byte. Each contains a `Red,Green,Blue` header followed by a second `R,G,B` header and numeric pulse-width readings. The evaluator skips these exact header rows and validates the numeric rows. Labels are inferred from the filenames, not additional columns.

| File | Class | Numeric rows |
|---|---|---:|
| lecturas_limon.csv | Lemon | 664 |
| lecturas_zanahoria.csv | Carrot | 664 |
| lecturas_papa.csv | Potato | 665 |
| lecturas_basura.csv | Background/other | 662 |

The acquisition conditions, sample identities, training partition and dataset license are not supplied. The class name `basura` is retained from the original files; its exact contents are unknown. Confirm rights to publish recordings before making the repository public. New captures belong in `captures/` and are ignored by Git by default.
