# Security Logic

## Rules implemented
- Correct password → unlock, green LED ON, failed-attempt counter reset.
- Wrong password → locker remains locked, red LED indication, counter increments.
- 3 wrong attempts → buzzer alarm, flashing red LED, 10-second keypad lockout.
- Correct access → auto-lock after 7 seconds.
- LCD only displays `*` characters, never the actual credential.

## Password storage
Hardcoding `2580` is acceptable for a classroom simulation because the goal is to demonstrate embedded I/O and control flow. It is **not** good production security. A stronger local design would store an editable credential in EEPROM/ESP32 NVS, restrict password reads, use a salted verifier instead of plaintext where practical, and combine the keypad with RFID/fingerprint for multi-factor access.

## Solenoid upgrade note
A real solenoid is an inductive load and must not be powered directly from an MCU pin. Use a suitable MOSFET/transistor, flyback diode, external supply, common ground, and proper enclosure/fuse design.
