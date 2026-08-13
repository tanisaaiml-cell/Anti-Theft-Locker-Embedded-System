# Components and Embedded Concepts

| Component | Purpose | I/O role | Expected behavior |
|---|---|---|---|
| Arduino UNO | Main microcontroller | Processes all signals | Executes authentication/control loop |
| 4×4 matrix keypad | Password input | Digital input matrix | Produces pressed key after row/column scan |
| Servo motor | Lock actuator simulation | PWM-like servo control output | 0° locked, 90° unlocked |
| 16×2 I2C LCD | User feedback | I2C output | Shows masked entry and security messages |
| Buzzer | Intrusion alert | Digital/tone output | Activates after 3 failures |
| Red LED | Denied/alarm status | Digital output | Lights on incorrect access and flashes in lockout |
| Green LED | Granted status | Digital output | Lights while locker is open |
| Breadboard/wires | Prototyping | Interconnection | Builds circuit without PCB |
| 5V supply | Electrical power | Power | Stable supply for logic; external supply preferred for real actuator loads |

## Concepts used
- **Microcontroller:** deterministic local decision-making.
- **GPIO:** keypad scanning and LED/buzzer control.
- **Matrix keypad:** reduces keypad wiring by arranging keys in rows/columns.
- **Servo/PWM control:** represents a physical latch without needing a solenoid driver.
- **I2C:** reduces LCD wiring to SDA/SCL plus power.
- **Password storage:** beginner build uses a constant in flash; editable production credentials should use EEPROM/NVS or secure storage.
- **String comparison:** checks entered credential against stored credential.
- **Attempt counter:** limits repeated guessing.
- **Timers:** auto-lock and temporary lockout use `millis()` for state timing.
- **State-based control:** behavior changes according to locked, unlocked, or lockout condition.
- **UART telemetry:** exposes events to the optional dashboard without changing the access-control decision path.
