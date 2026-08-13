# Architecture

## Simple explanation
The keypad is the input. Arduino reads the digits, compares them with a stored password, and decides whether to move the servo. The LCD tells the user what happened. LEDs and the buzzer provide security feedback.

## Technical explanation
The firmware is a small state-based access-control system with **LOCKED**, **UNLOCKED**, and **LOCKOUT** behavior. It scans a matrix keypad over GPIO, stores the current credential entry in RAM, compares it against a local credential, controls a servo actuator, emits local HMI feedback, counts authentication failures, applies a timed lockout, and emits JSON event telemetry over UART for the optional dashboard.

## Data/control flow
```text
User → 4×4 Keypad → Arduino UNO → Password Verification
                               ├─ Correct → Servo Unlock → Green LED → Auto-lock timer
                               └─ Wrong   → Attempt Counter → Red LED
                                                   └─ 3 failures → Buzzer + Lockout
Arduino UNO → LCD messages
Arduino UNO → Serial JSON → Python Serial Bridge → Flask Dashboard → Event Log
```

## Inputs / outputs
| Type | Item | Role |
|---|---|---|
| Input | Keypad digits | Credential entry |
| Input | A / * / # / B | Clear / backspace / submit / lock |
| Processing | Password comparison | Authentication decision |
| Processing | Attempt counter | Brute-force protection demo |
| Processing | Timers | Auto-lock and lockout |
| Output | Servo | Mechanical lock representation |
| Output | LCD | Human-machine interface |
| Output | LEDs | Granted/denied indication |
| Output | Buzzer | Alarm after repeated failures |
| Output | UART JSON | Dashboard telemetry |
