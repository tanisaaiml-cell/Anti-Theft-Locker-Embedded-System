# Interview Preparation — 10 Questions and Strong Answers

1. **Explain your project.**  
   I built an embedded anti-theft locker that authenticates a user through a 4×4 keypad. An Arduino compares the masked credential, controls a servo lock, shows status on an I2C LCD, and uses LEDs plus a buzzer for security feedback. After three failed attempts it enters a timed lockout, and after successful access it automatically locks again. I also added UART JSON telemetry and a Flask dashboard so security events can be demonstrated without hardware and viewed from a computer.

2. **Why did you use a matrix keypad?**  
   It provides many keys using fewer GPIO pins by scanning row/column intersections; a 4×4 keypad needs eight signal lines rather than one dedicated line per key.

3. **How is the password protected on the display?**  
   I store typed digits in RAM for comparison but display only `*`, so shoulder-surfing from the LCD is reduced.

4. **What happens after three wrong attempts?**  
   The locker remains locked, the buzzer and red LED indicate an alarm, keypad input is temporarily blocked for 10 seconds, then the failure counter resets.

5. **Why use `millis()` for auto-lock?**  
   It supports time-based state changes without relying on a long blocking delay, so the firmware can remain responsive.

6. **Servo vs solenoid lock?**  
   A servo is safer and easier for simulation because position is directly controlled. A solenoid is closer to some real locks but needs a MOSFET/transistor driver, flyback diode and external supply.

7. **What embedded concepts are demonstrated?**  
   GPIO, matrix scanning, I2C, actuator control, timers, state-based logic, authentication, local HMI, alarm handling and UART telemetry.

8. **What would you improve for production?**  
   I would use protected nonvolatile credential storage, stronger authentication, secure enclosure/tamper sensing, power-failure handling, watchdogs, event timestamps, and authenticated network communication.

9. **How did you test the system?**  
   I created positive, negative and boundary cases including correct/incorrect credentials, repeated failures, empty input, key controls, auto-lock, restart and rapid input, and I verify both actuator and display/alarm outputs.

10. **Why add a dashboard to an embedded project?**  
   The embedded controller remains responsible for safety-critical local access, while the dashboard provides observability: current lock state, failed attempts, alarm state and event history. This mirrors how embedded devices are often paired with monitoring software.
