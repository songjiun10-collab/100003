#include <Servo.h>

// Actual hardware: 1 servo (dispense gate), 1 button. No sensors —
// pressing the button directly triggers a dispense.
const int PIN_SERVO  = 5; // MG996R Dispense Gate
const int PIN_SELECT = 7; // Dispense button (active LOW, wired with INPUT_PULLUP)

Servo dispenser;
bool lastButtonState = HIGH;

void dispenseItem() {
  Serial.println(">> Dispensing item!");

  dispenser.write(45);
  delay(1200); // Wait for the item to drop
  dispenser.write(90);
}

void setup() {
  Serial.begin(9600);

  pinMode(PIN_SELECT, INPUT_PULLUP);
  dispenser.attach(PIN_SERVO);
  dispenser.write(90); // Home position

  Serial.println("==============================================");
  Serial.println(" Button-Triggered Dispenser ");
  Serial.println("==============================================");
}

void loop() {
  bool state = digitalRead(PIN_SELECT);

  if (lastButtonState == HIGH && state == LOW) {
    dispenseItem();
  }

  lastButtonState = state;
  delay(20);
}
