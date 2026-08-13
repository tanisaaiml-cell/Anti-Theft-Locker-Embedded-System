#pragma once
// Reference interface for splitting the sketch into modules in a larger project.
// The ready-to-run Arduino implementation is in arduino_code/AntiTheftLocker/AntiTheftLocker.ino.

enum class LockerState { LOCKED, UNLOCKED, LOCKOUT };

struct LockerStatus {
  LockerState state;
  unsigned char failedAttempts;
};
