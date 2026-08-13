#include <Keypad.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// -------------------- Hardware configuration --------------------
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

Servo lockServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int SERVO_PIN = 10;
const int BUZZER_PIN = 11;
const int RED_LED_PIN = 12;
const int GREEN_LED_PIN = 13;

const int LOCK_ANGLE = 0;
const int UNLOCK_ANGLE = 90;
const unsigned long AUTO_LOCK_MS = 7000;
const unsigned long LOCKOUT_MS = 10000;
const byte MAX_ATTEMPTS = 3;

const String STORED_PASSWORD = "2580";
String enteredPassword = "";
byte failedAttempts = 0;
bool lockerUnlocked = false;
bool lockoutActive = false;
unsigned long unlockStartedAt = 0;
unsigned long lockoutStartedAt = 0;

// -------------------- Utility functions --------------------
void showMessage(const String &line1, const String &line2 = "") {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1.substring(0, 16));
  lcd.setCursor(0, 1);
  lcd.print(line2.substring(0, 16));
}

void emitEvent(const String &type, const String &message) {
  // Machine-readable JSON line for the optional dashboard serial bridge.
  Serial.print("{\"type\":\"");
  Serial.print(type);
  Serial.print("\",\"message\":\"");
  Serial.print(message);
  Serial.print("\",\"attempts\":");
  Serial.print(failedAttempts);
  Serial.print(",\"locked\":");
  Serial.print(lockerUnlocked ? "false" : "true");
  Serial.println("}");
}

void resetIndicators() {
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);
  noTone(BUZZER_PIN);
}

void lockLocker(const String &reason = "Locker locked") {
  lockerUnlocked = false;
  lockServo.write(LOCK_ANGLE);
  digitalWrite(GREEN_LED_PIN, LOW);
  showMessage("Locker Locked", "Enter Password");
  emitEvent("LOCKED", reason);
}

void unlockLocker() {
  lockerUnlocked = true;
  unlockStartedAt = millis();
  failedAttempts = 0;
  lockoutActive = false;
  resetIndicators();
  digitalWrite(GREEN_LED_PIN, HIGH);
  lockServo.write(UNLOCK_ANGLE);
  showMessage("Access Granted", "Locker Open");
  emitEvent("ACCESS_GRANTED", "Correct password - locker unlocked");
}

void triggerAlarm() {
  lockoutActive = true;
  lockoutStartedAt = millis();
  digitalWrite(RED_LED_PIN, HIGH);
  digitalWrite(GREEN_LED_PIN, LOW);
  tone(BUZZER_PIN, 1200);
  showMessage("Too Many", "Attempts!");
  emitEvent("ALARM", "Three wrong attempts - temporary lockout");
}

void accessDenied() {
  failedAttempts++;
  digitalWrite(RED_LED_PIN, HIGH);
  digitalWrite(GREEN_LED_PIN, LOW);
  tone(BUZZER_PIN, 900, 300);
  showMessage("Access Denied", "Attempt " + String(failedAttempts) + "/3");
  emitEvent("ACCESS_DENIED", "Incorrect password");
  delay(900);
  digitalWrite(RED_LED_PIN, LOW);

  if (failedAttempts >= MAX_ATTEMPTS) {
    triggerAlarm();
  } else {
    showMessage("Enter Password", String(failedAttempts) + " failed");
  }
}

void updateMaskedPassword() {
  String stars = "";
  for (unsigned int i = 0; i < enteredPassword.length(); i++) stars += '*';
  showMessage("Enter Password", stars);
}

void submitPassword() {
  if (enteredPassword.length() == 0) {
    showMessage("No Password", "Enter digits");
    delay(700);
    showMessage("Enter Password", "");
    return;
  }

  if (enteredPassword == STORED_PASSWORD) unlockLocker();
  else accessDenied();
  enteredPassword = "";
}

void handleKey(char key) {
  if (lockoutActive) return;

  if (key >= '0' && key <= '9') {
    if (enteredPassword.length() < 8) {
      enteredPassword += key;
      updateMaskedPassword();
    }
  } else if (key == 'A') {
    enteredPassword = "";
    showMessage("Input Cleared", "Enter Password");
    emitEvent("INPUT_CLEAR", "Password entry cleared");
    delay(500);
    showMessage("Enter Password", "");
  } else if (key == '*') {
    if (enteredPassword.length() > 0) {
      enteredPassword.remove(enteredPassword.length() - 1);
      updateMaskedPassword();
    }
  } else if (key == '#') {
    submitPassword();
  } else if (key == 'B') {
    enteredPassword = "";
    lockLocker("Manual lock key pressed");
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  lockServo.attach(SERVO_PIN);
  lcd.init();
  lcd.backlight();

  resetIndicators();
  lockServo.write(LOCK_ANGLE);
  showMessage("Anti-Theft", "Locker Ready");
  delay(1200);
  showMessage("Enter Password", "");
  emitEvent("BOOT", "System initialized and locker secured");
}

void loop() {
  unsigned long now = millis();

  if (lockoutActive) {
    // Flash red LED while alarm is active.
    digitalWrite(RED_LED_PIN, ((now / 250) % 2) ? HIGH : LOW);
    if (now - lockoutStartedAt >= LOCKOUT_MS) {
      lockoutActive = false;
      failedAttempts = 0;
      noTone(BUZZER_PIN);
      digitalWrite(RED_LED_PIN, LOW);
      showMessage("Lockout Ended", "Enter Password");
      emitEvent("LOCKOUT_END", "Temporary lockout ended");
      delay(700);
      showMessage("Enter Password", "");
    }
    return;
  }

  if (lockerUnlocked && now - unlockStartedAt >= AUTO_LOCK_MS) {
    lockLocker("Auto-lock timeout reached");
  }

  char key = keypad.getKey();
  if (key) handleKey(key);
}
