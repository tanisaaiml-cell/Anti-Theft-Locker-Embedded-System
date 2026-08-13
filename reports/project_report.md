# Anti-Theft Locker System — Project Report

## Abstract
This project demonstrates a low-cost electronic access-control locker using keypad authentication, a microcontroller, a servo lock, LCD feedback, status LEDs and an intrusion alarm. It supports both real hardware and virtual simulation. A companion Flask dashboard adds event monitoring and proof-of-work value.

## Problem statement
Traditional key-only lockers can suffer from key loss, duplication and no automatic response to repeated unauthorized attempts. This project demonstrates controlled electronic access and basic brute-force deterrence.

## Industry relevance
The same architecture pattern appears in bank/office lockers, hotel safes, school lockers, warehouse cabinets, home security systems and industrial access-control enclosures. Business value includes controlled access, lower unauthorized entry risk, event auditability, automatic alarm behavior and low-cost automation.

## Chosen build
Arduino UNO + 4×4 keypad + I2C 16×2 LCD + servo + buzzer + red/green LEDs. It is recommended for students because it is easy to simulate, inexpensive, and demonstrates core embedded concepts without requiring internet connectivity.

## Options
- **Easy:** UNO + keypad + servo + buzzer + LED. Lowest complexity; hardware optional because simulation is sufficient.
- **Recommended:** UNO/ESP32 + keypad + servo/solenoid + LCD + buzzer + LEDs. Balanced learning outcome and demonstrability.
- **Advanced:** ESP32 + keypad + OLED + solenoid + optional RFID/fingerprint + Wi-Fi notifications + persistent logs. Best for extension work; still simulatable in parts.

## Workflow
User enters password → keypad → microcontroller → verification → correct: unlock and auto-lock → wrong: increment attempts → third failure: alarm and temporary lockout.

## Deliverables
Firmware, Wokwi simulation files, circuit wiring, dashboard, test matrix, sample outputs, implementation guide, GitHub plan, screenshot checklist and interview preparation are all included in this repository.
