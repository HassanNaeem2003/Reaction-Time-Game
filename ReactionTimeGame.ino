/****************************************************
 * Project: Reaction Time Game
 * Description: Measures how fast the user can press a button
 *              after a random signal. Potentiometer sets difficulty.
 * Components:
 * - Arduino Uno
 * - Push Button
 * - 10k Potentiometer
 * - 16x2 LCD
 ****************************************************/

#include <LiquidCrystal.h>

// LCD pin connections
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Button pin
const int buttonPin = 7;

// Potentiometer pin
const int potPin = A0;

// Game variables
bool waitingForPress = false;
unsigned long startTime = 0;
unsigned long reactionTime = 0;
int difficulty = 0; // Will map pot to random delay range

void setup() {
  Serial.begin(9600);
  lcd.begin(16,2);
  pinMode(buttonPin, INPUT_PULLUP); // Button uses internal pull-up
  lcd.print("Reaction Game");
  lcd.setCursor(0,1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Read potentiometer for difficulty (1-5 seconds delay)
  int potValue = analogRead(potPin);
  difficulty = map(potValue, 0, 1023, 1000, 5000); // ms delay

  if (!waitingForPress) {
    // Start phase
    lcd.setCursor(0,0);
    lcd.print("Get Ready...     ");
    delay(500); // Small pause

    lcd.setCursor(0,1);
    lcd.print("Wait for signal ");
    delay(difficulty); // Randomized waiting

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("PRESS NOW!");
    waitingForPress = true;
    startTime = millis();
  }

  // Wait for button press
  if (waitingForPress && digitalRead(buttonPin) == LOW) {
    reactionTime = millis() - startTime; // Calculate reaction time
    waitingForPress = false;

    // Display result
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Your time:");
    lcd.setCursor(0,1);
    lcd.print(reactionTime);
    lcd.print(" ms        ");

    Serial.print("Reaction Time: ");
    Serial.println(reactionTime);

    delay(2000); // Wait before next round
    lcd.clear();
  }
}
