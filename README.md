# Anti-Theft Locker Embedded System

> Embedded systems-based electronic locker with keypad authentication, servo/solenoid-ready locking logic, failed-attempt detection, buzzer security alerts, LCD feedback, virtual simulation, and an optional live security dashboard.

## Overview
This project is designed as a student-friendly but portfolio-ready embedded security system. It supports **real Arduino hardware** and **Wokwi virtual simulation**, so the full control logic can be demonstrated even without physical components.

## Core features
- 4×4 keypad password authentication
- Password masking on LCD
- Servo lock/unlock control
- Correct/incorrect access indication
- 3-failed-attempt alarm and temporary lockout
- Automatic re-lock after successful access
- Serial JSON security events
- Flask dashboard with live state + event history
- Demo dashboard controls for hardware-free presentation

## Default controls
- Password: **2580**
- `#` submit
- `A` clear
- `*` backspace
- `B` manual lock

## Architecture
```text
Keypad ─────┐
            ▼
        Arduino UNO ───► Servo lock
            │           LEDs / Buzzer
            ├──────────► I2C LCD
            │
            └─ UART JSON ─► Serial Bridge ─► Flask Dashboard
```
See `docs/ARCHITECTURE.md` for detailed data/control flow.

## Components
Recommended build: Arduino UNO, 4×4 matrix keypad, SG90-style servo, 16×2 I2C LCD, buzzer, red LED, green LED, 2×220Ω resistors, breadboard, jumper wires and power supply. See `docs/COMPONENTS.md`.

## Circuit connections
See `circuit_diagram/wiring_table.md` and `circuit_diagram/circuit_diagram.svg`.

Key wiring:
- Keypad rows → D9,D8,D7,D6
- Keypad columns → D5,D4,D3,D2
- Servo signal → D10
- Buzzer → D11
- Red LED → D12 through 220Ω
- Green LED → D13 through 220Ω
- LCD SDA/SCL → A4/A5

## Run on real hardware
1. Install Arduino IDE.
2. Open `arduino_code/AntiTheftLocker/AntiTheftLocker.ino`.
3. Select **Arduino UNO** and the correct COM port.
4. Install `Keypad`, `Servo`, and a compatible `LiquidCrystal_I2C` library if not present.
5. Connect the circuit according to the wiring table.
6. Upload the sketch.
7. Open Serial Monitor at **9600 baud**.
8. Enter `2580` then press `#`.
9. Verify servo unlocks and automatically re-locks after 7 seconds.
10. Enter a wrong password three times to verify the alarm and 10-second lockout.

## Run virtually in Wokwi
Use the ready files in `simulation/wokwi/`:
- `sketch.ino`
- `diagram.json`
- `libraries.txt`

Create/import an Arduino UNO project, replace the generated files, then run the simulation. See `simulation/wokwi/README.md`.

## Run dashboard — no hardware required
### Windows
Double-click `run_dashboard.bat`, or run:
```bash
cd dashboard
python -m venv .venv
.venv\Scripts\activate
pip install -r requirements.txt
python app.py
```
Open `http://127.0.0.1:5000` and use the demo controls.

### Connect dashboard to Arduino
Keep the dashboard running, then in a second terminal:
```bash
cd dashboard
python serial_bridge.py COM5
```
Replace `COM5` with the Arduino port. The firmware sends JSON lines at 9600 baud.

## Authentication logic
```text
Correct password → unlock + green LED + reset failures → auto-lock after 7 s
Wrong password   → red LED + failedAttempts++
3 wrong attempts → locker stays locked + buzzer + flashing red LED + 10 s lockout
```
For a classroom build, the password is hardcoded. See `docs/SECURITY_LOGIC.md` for production-oriented improvements.

## Testing
`outputs/test_results.csv` contains the full test matrix. `outputs/sample_serial_output.txt` shows expected telemetry.

## Project structure
```text
Anti-Theft-Locker-Embedded-System/
├── arduino_code/          # Ready Arduino sketch
├── circuit_diagram/       # Wiring table + SVG diagram
├── dashboard/             # Flask dashboard + serial bridge
├── docs/                  # Architecture, security, testing, interview prep
├── outputs/               # Sample serial output + test CSV
├── reports/               # Submission-ready project report source
├── screenshots/           # Exact proof checklist
├── simulation/wokwi/      # Ready virtual simulation files
├── src/                   # Modularization reference
├── README.md
├── .gitignore
├── run_dashboard.bat
└── run_dashboard.sh
```

## GitHub strategy
Recommended repository name: **Anti-Theft-Locker-Embedded-System**

Recommended topics: `embedded-systems`, `arduino`, `esp32`, `keypad`, `security-system`, `servo-motor`, `embedded-c`, `access-control`, `electronics`, `automation`.

Exact Git commands and an 8-day proof plan are in `docs/GITHUB_PROOF_PLAN.md`.

## Screenshots to add
Follow `screenshots/README.md` and capture the Wokwi circuit, password screens, servo states, alarm, LEDs, Serial Monitor, dashboard, source code and GitHub README.

## Future improvements
- EEPROM/NVS credential update
- RFID or fingerprint second factor
- Door/reed tamper sensor
- Real solenoid driver stage
- RTC timestamps
- ESP32 Wi-Fi alerts
- Encrypted/authenticated remote telemetry
- Admin password-change workflow
- Persistent audit logs

## Learning outcomes
GPIO, matrix keypad scanning, I2C, servo control, timers, state machines, basic authentication, alarm logic, testing, UART telemetry, dashboard integration and GitHub documentation.

## Interview preparation
See `docs/INTERVIEW_PREP.md` for 10 predicted questions and strong answers, including **“Explain your project.”**

## Author
**Tanisa Das**  
Embedded Systems Course Project
