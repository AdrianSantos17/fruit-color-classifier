"""Capture positive RGB pulse widths from the Arduino serial port."""
import argparse
import csv
import time
from pathlib import Path


def parse_line(line):
    parts = line.strip().split(',')
    if len(parts) != 3:
        return None
    try:
        values = tuple(int(p) for p in parts)
    except ValueError:
        return None
    return values if all(0 < p <= 100000 for p in values) else None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', required=True, help='e.g. /dev/ttyACM0 or COM3')
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--seconds', type=float, default=300)
    parser.add_argument('--baud', type=int, default=9600)
    args = parser.parse_args()
    if args.seconds <= 0:
        parser.error('--seconds must be positive')
    if args.output.exists():
        parser.error('output already exists; choose a new file')
    import serial
    args.output.parent.mkdir(parents=True, exist_ok=True)
    count = 0
    with serial.Serial(args.port, args.baud, timeout=0.2) as device:
        with args.output.open('x', newline='', encoding='utf-8') as f:
            writer = csv.writer(f)
            writer.writerow(['Red', 'Green', 'Blue'])
            start = time.monotonic()
            try:
                while time.monotonic() - start < args.seconds:
                    line = device.readline().decode('ascii', errors='ignore').strip()
                    if line == 'FIN':
                        break
                    row = parse_line(line)
                    if row is not None:
                        writer.writerow(row)
                        count += 1
            except KeyboardInterrupt:
                pass
    print(f'Saved {count} readings to {args.output}')


if __name__ == '__main__':
    main()
