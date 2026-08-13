# 12-Phase Implementation Plan

| Phase | Objective | Main tasks | Expected output | Common mistake | Verify |
|---|---|---|---|---|---|
| 1 | Environment | Arduino IDE, board selection, libraries | Sketch compiles | Wrong board/library | Compile blank sketch |
| 2 | Keypad | Wire and scan matrix | Keys print correctly | Row/column order mismatch | Serial-print keys |
| 3 | LCD | Connect I2C display | Text appears | Wrong I2C address | Show test message |
| 4 | Password input | Collect/mask digits | `****` shown | Buffer not cleared | Enter/clear repeatedly |
| 5 | Verification | Compare to 2580 | Granted/denied path | Using `==` incorrectly in C char arrays | Test both paths |
| 6 | Servo | Lock/unlock angles | Physical movement | Powering large servo from weak source | Test 0°/90° |
| 7 | Attempts | Count failures | 1/3, 2/3, 3/3 | Not resetting on success | Wrong→correct test |
| 8 | Alarm | Buzzer + red LED | Alarm at third fail | No common ground | Trigger 3 failures |
| 9 | Auto-lock | Timed relock | Relocks after 7 s | Long blocking delays | Observe timeout |
| 10 | Integration | Combine modules | Full workflow | Pin conflicts | Run all scenarios |
| 11 | Testing | Execute test matrix | Evidence + CSV | Testing only success path | Use `outputs/test_results.csv` |
| 12 | GitHub | Organize, document, commit | Portfolio-ready repo | Missing screenshots/README | Review checklist |
