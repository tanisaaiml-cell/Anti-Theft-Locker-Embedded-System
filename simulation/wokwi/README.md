# Wokwi Simulation

1. Create a new **Arduino UNO** project in Wokwi.
2. Replace the generated `sketch.ino` with this folder's `sketch.ino`.
3. Add/replace `diagram.json` with this folder's `diagram.json`.
4. Add `libraries.txt` if Wokwi asks for third-party libraries.
5. Start simulation.
6. Default password: **2580**. Press `#` to submit.
7. `A` clears, `*` backspaces, `B` locks immediately.
8. After 3 wrong submissions, the buzzer alarm/lockout activates for 10 seconds.
9. Correct access automatically re-locks after 7 seconds.

If a simulator version uses a different I2C LCD address, change `0x27` in the sketch to the address shown by the simulator.
