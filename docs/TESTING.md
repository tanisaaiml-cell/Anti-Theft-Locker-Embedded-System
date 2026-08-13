# Testing Strategy

The ready test matrix is in `outputs/test_results.csv`. Run every case and replace the final column with your actual PASS/FAIL observation for submission.

Important coverage includes correct password, wrong password, three consecutive failures, incomplete entry, clear/backspace/submit keys, servo lock/unlock, auto-lock, alarm, valid-login reset, power restart and rapid keypad input.

## Sample LCD sequence
```text
Enter Password
****

Access Granted
Locker Open

Locker Locked
Enter Password

Access Denied
Attempt 1/3

Too Many
Attempts!
```
