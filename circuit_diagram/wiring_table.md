# Complete Wiring — Arduino UNO Recommended Build

| Module | Module pin | Arduino UNO pin | Notes |
|---|---|---|---|
| Keypad | R1,R2,R3,R4 | D9,D8,D7,D6 | Matrix row scanning |
| Keypad | C1,C2,C3,C4 | D5,D4,D3,D2 | Matrix column scanning |
| Servo | Signal | D10 | Servo control signal |
| Servo | VCC | 5V | For real hardware, use a stable external 5V supply for higher-current servos; common ground is required |
| Servo | GND | GND | Common ground |
| Buzzer | + | D11 | Firmware uses `tone()` |
| Buzzer | - | GND | Ground |
| Red LED | Anode | D12 through 220Ω | Access denied / alarm |
| Red LED | Cathode | GND | — |
| Green LED | Anode | D13 through 220Ω | Access granted |
| Green LED | Cathode | GND | — |
| I2C LCD | SDA | A4 | I2C data |
| I2C LCD | SCL | A5 | I2C clock |
| I2C LCD | VCC | 5V | Power |
| I2C LCD | GND | GND | Ground |

**Default password:** `2580`  
**Submit:** `#` · **Clear:** `A` · **Backspace:** `*` · **Manual lock:** `B`

For a solenoid-lock upgrade, do **not** drive the solenoid directly from a GPIO. Use a MOSFET/transistor driver, flyback diode and a separate suitable supply.
