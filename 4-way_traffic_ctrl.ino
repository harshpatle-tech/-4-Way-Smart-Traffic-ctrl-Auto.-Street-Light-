#include <LiquidCrystal.h>

// LCD setup
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// Signal pin mapping
int red[]    = {8, 11, A0, A3};
int yellow[] = {9, 12, A1, A4};
int green[]  = {10, 13, A2, A5};

void setup() {
  // Set LED pins as OUTPUT
  for (int i = 0; i < 4; i++) {
    pinMode(red[i], OUTPUT);
    pinMode(yellow[i], OUTPUT);
    pinMode(green[i], OUTPUT);
  }

  // Initialize LCD
  lcd.begin(16, 2);
  lcd.print(" Traffic System ");
}

void loop() {
  for (int i = 0; i < 4; i++) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Road ");
    lcd.print(i + 1);
    lcd.print(": GREEN");

    // Green for current signal
    digitalWrite(green[i], HIGH);
    digitalWrite(red[i], LOW);
    digitalWrite(yellow[i], LOW);

    // All others Red
    for (int j = 0; j < 4; j++) {
      if (j != i) {
        digitalWrite(red[j], HIGH);
        digitalWrite(yellow[j], LOW);
        digitalWrite(green[j], LOW);
      }
    }

    delay(5000); // Green ON time

    // Yellow light
    digitalWrite(green[i], LOW);
    digitalWrite(yellow[i], HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Yellow...");

    delay(2000); // Yellow ON time

    digitalWrite(yellow[i], LOW);
  }
}