#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// IR sensor pins
const int irPins[4] = {8, 9, 10, 11};
// Relay pins
const int relayPins[4] = {12, A2, A0, A1};

// Status text
String lightStatus[4] = {"OFF", "OFF", "OFF", "OFF"};

void setup() {
  lcd.begin(16, 2);
  
  lcd.setCursor(4, 0);
  lcd.print("Automatic");
  lcd.setCursor(3, 1);
  lcd.print("Street Light");
  delay(2000);
  lcd.clear();

  for (int i = 0; i < 4; i++) {
    pinMode(irPins[i], INPUT);
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], HIGH);  // Turn OFF (relay is active LOW)
  }
}

void loop() {
  for (int i = 0; i < 4; i++) {
    int state = digitalRead(irPins[i]);
    if (state == LOW) {
      digitalWrite(relayPins[i], LOW); // Light ON
      lightStatus[i] = "ON ";
    } else {
      digitalWrite(relayPins[i], HIGH); // Light OFF
      lightStatus[i] = "OFF";
    }
  }

  // Update LCD
  lcd.setCursor(0, 0);
  lcd.print("L1:" + lightStatus[0] + " L2:" + lightStatus[1]);
  lcd.setCursor(0, 1);
  lcd.print("L3:" + lightStatus[2] + " L4:" + lightStatus[3]);

  delay(500);
}