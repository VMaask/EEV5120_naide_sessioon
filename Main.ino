/*
* Nimetus: Näidisprogramm
* Kirjeldus: Praktikumi programmeerimise näide
* Autor: Vahur Maask
* Kuupäev: 28.11.2026
*/

// Pin definitions
const int LED1 = 9;       // LED connected to PWM pin 9
const int S1 = 2;         // Pushbutton connected to pin 2
const int R1 = A0;        // Potentiometer connected to A0

// Variables
bool ledState = false;
bool lastButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(S1, INPUT_PULLUP);

  analogWrite(LED1, 0);
}

void loop() {

  // Read pushbutton
  bool buttonState = digitalRead(S1);

  // Button debounce
  if (buttonState != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {

    // Detect button press
    static bool stableButtonState = HIGH;

    if (buttonState != stableButtonState) {
      stableButtonState = buttonState;

      if (stableButtonState == LOW) {
        // Toggle LED state
        ledState = !ledState;
      }
    }
  }

  lastButtonState = buttonState;

  // Check LED state
  if (ledState == true) {

    // Read potentiometer voltage
    int potValue = analogRead(R1);

    // Convert potentiometer value to LED brightness
    // 0-1023 becomes 0-255 (0-100%)
    int brightness = map(potValue, 0, 1023, 0, 255);

    // Set LED brightness
    analogWrite(LED1, brightness);

  } else {

    // Turn LED off
    analogWrite(LED1, 0);
  }
}
