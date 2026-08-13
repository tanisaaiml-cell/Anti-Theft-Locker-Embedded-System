# Dashboard

## Demo mode (no hardware)
```bash
cd dashboard
python -m venv .venv
# Windows
.venv\Scripts\activate
pip install -r requirements.txt
python app.py
```
Open `http://127.0.0.1:5000`.

Use the demo buttons to simulate correct access, wrong access, alarm, lock and unlock states.

## Hardware mode
1. Keep `python app.py` running.
2. Connect the Arduino by USB and note its COM port from Arduino IDE / Device Manager.
3. In a second terminal run:
```bash
python serial_bridge.py COM5
```
Replace `COM5` with the actual port. The Arduino sends one JSON event per security action at 9600 baud; the bridge forwards it to the dashboard.
