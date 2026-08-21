#include "PinConfig.h"
#include "ServoController.h"

// Actual hardware: 1 laser break-beam sensor, 1 servo (dispense gate), 1 button.
// There is no ultrasonic or light sensor, so coin size/denomination can't be
// classified — each laser trigger is just counted as one generic coin.
ServoController dispenser;

// TODO: set to the actual vend price, in coin counts (each laser break = 1 coin).
const int ITEM_PRICE = 3;

int insertedCount = 0;
bool itemSelected = false;

bool lastSelectState = HIGH;
bool lastLaserState = HIGH;

void dispenseItem() {
  Serial.println(">> Dispensing item!");

  dispenser.write(45);
  delay(1200); // Wait for the item to drop
  dispenser.write(90);

  itemSelected = false;
  insertedCount = 0;
}

// Reads the select button and latches a press as "start a purchase",
// resetting the coin count so payment starts fresh.
void checkItemSelection() {
  bool state = digitalRead(PIN_SELECT);

  if (lastSelectState == HIGH && state == LOW) {
    itemSelected = true;
    insertedCount = 0;
    Serial.print(">> Item selected. Price: ");
    Serial.print(ITEM_PRICE);
    Serial.println(" coins. Please insert coins.");
  }

  lastSelectState = state;
}

// Reads the laser sensor and counts one coin per beam break.
// NOTE: assumes the module outputs LOW when the beam is blocked; if your
// module is wired the opposite way, swap LOW/HIGH below.
void checkCoinInsertion() {
  bool state = digitalRead(PIN_LASER_SENSOR);

  if (lastLaserState == HIGH && state == LOW) {
    insertedCount++;
    Serial.print("[COIN IN] Count: ");
    Serial.println(insertedCount);

    if (itemSelected) {
      if (insertedCount >= ITEM_PRICE) {
        dispenseItem();
      } else {
        Serial.print(">> Balance: ");
        Serial.print(insertedCount);
        Serial.print(" / ");
        Serial.println(ITEM_PRICE);
      }
    }

    delay(300); // Cooldown to avoid double counting the same coin
  }

  lastLaserState = state;
}

void setup() {
  Serial.begin(9600);

  pinMode(PIN_LASER_SENSOR, INPUT);
  pinMode(PIN_SELECT, INPUT_PULLUP);
  dispenser.attach(PIN_SERVO);

  Serial.println("==============================================");
  Serial.println(" Laser-Sensor Coin Counter / Dispenser ");
  Serial.println("==============================================");
}

void loop() {
  checkItemSelection();
  checkCoinInsertion();
  delay(20);
}
