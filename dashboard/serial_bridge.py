"""Read JSON event lines from Arduino Serial and forward them to the Flask dashboard.

Example:
    python serial_bridge.py COM5
"""
import json
import sys
import time
import serial
import requests

if len(sys.argv) < 2:
    print("Usage: python serial_bridge.py COM5")
    raise SystemExit(1)

port = sys.argv[1]
ser = serial.Serial(port, 9600, timeout=1)
time.sleep(2)
print(f"Reading {port} at 9600 baud. Ctrl+C to stop.")

while True:
    raw = ser.readline().decode("utf-8", errors="ignore").strip()
    if not raw:
        continue
    print(raw)
    try:
        payload = json.loads(raw)
        requests.post("http://127.0.0.1:5000/api/ingest", json=payload, timeout=2)
    except json.JSONDecodeError:
        pass
    except requests.RequestException as exc:
        print("Dashboard not reachable:", exc)
