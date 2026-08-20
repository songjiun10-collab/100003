#include "PinConfig.h"
#include "Sensors.h"
#include "ServoController.h"
#include "CoinTypes.h"

// Hardware instances with exact 3 sensors from photo:
// 1. HC-SR04 Ultrasonic (TRIG: D2, ECHO: D3)
// 2. IR Obstacle Sensor (DO: D4)
// 3. HW-483 LDR Light Sensor (AO: A0)
SensorManager sensors(PIN_ULTRASONIC_TRIG, PIN_ULTRASONIC_ECHO, PIN_IR_OBSTACLE, PIN_LDR_ANALOG);

ServoController servo1; // Servo 1: Main Coin Drop / Route Gate
ServoController servo2; // Servo 2: Coin Bin Sorting Gate

// Baseline distance to empty chute bottom (in mm)
const float EMPTY_BASELINE_MM = 120.0;

// Light sensor threshold (when coin enters slot, light drops below threshold)
const int LIGHT_COVER_THRESHOLD = 300;

// Coin size classification bands (in mm from the ultrasonic sensor).
// NOTE: These are calibration values tied to this specific chute geometry;
// recalibrate for any change in sensor mounting height or coin chute.
const float DISTANCE_MAX_500WON = 95.0;
const float DISTANCE_MAX_100WON = 99.0;
const float DISTANCE_MAX_50WON  = 103.0;
const float DISTANCE_MAX_10WON  = 107.0;
const float DISTANCE_NONE_MARGIN_MM = 5.0; // Ignore readings this close to the empty baseline

// Coin Counters
unsigned long totalAmount = 0;
int count10 = 0, count50 = 0, count100 = 0, count500 = 0;

// Item Selection (2 push buttons: PIN_SELECT_A / PIN_SELECT_B)
enum SelectedItem { ITEM_NONE, ITEM_A, ITEM_B };

// TODO: set these to the actual vend prices for each item.
const unsigned long ITEM_A_PRICE = 300;
const unsigned long ITEM_B_PRICE = 500;

SelectedItem selectedItem = ITEM_NONE;
unsigned long insertedAmount = 0; // Balance collected toward the currently selected item

bool lastSelectAState = HIGH;
bool lastSelectBState = HIGH;

CoinType classifyCoin(float distanceMM) {
  if (distanceMM < 0 || distanceMM > (EMPTY_BASELINE_MM - DISTANCE_NONE_MARGIN_MM)) {
    return COIN_NONE;
  }

  if (distanceMM <= DISTANCE_MAX_500WON) {
    return COIN_500WON;
  } else if (distanceMM <= DISTANCE_MAX_100WON) {
    return COIN_100WON;
  } else if (distanceMM <= DISTANCE_MAX_50WON) {
    return COIN_50WON;
  } else if (distanceMM <= DISTANCE_MAX_10WON) {
    return COIN_10WON;
  } else {
    return COIN_UNKNOWN;
  }
}

void dispenseItem() {
  unsigned long price = (selectedItem == ITEM_A) ? ITEM_A_PRICE : ITEM_B_PRICE;
  unsigned long change = insertedAmount - price;

  Serial.print(">> Dispensing ");
  Serial.print(selectedItem == ITEM_A ? "Item A" : "Item B");
  Serial.println("!");

  if (change > 0) {
    Serial.print(">> Change due: ");
    Serial.print(change);
    Serial.println(" KRW");
  }

  selectedItem = ITEM_NONE;
  insertedAmount = 0;
}

// Reads the two selection buttons and latches a newly pressed one as the
// active item, resetting the balance so payment starts fresh per item.
void checkItemSelection() {
  bool stateA = digitalRead(PIN_SELECT_A);
  bool stateB = digitalRead(PIN_SELECT_B);

  if (lastSelectAState == HIGH && stateA == LOW) {
    selectedItem = ITEM_A;
    insertedAmount = 0;
    Serial.print(">> Item A selected. Price: ");
    Serial.print(ITEM_A_PRICE);
    Serial.println(" KRW. Please insert coins.");
  }
  if (lastSelectBState == HIGH && stateB == LOW) {
    selectedItem = ITEM_B;
    insertedAmount = 0;
    Serial.print(">> Item B selected. Price: ");
    Serial.print(ITEM_B_PRICE);
    Serial.println(" KRW. Please insert coins.");
  }

  lastSelectAState = stateA;
  lastSelectBState = stateB;
}

void processCoinSorting(CoinType coin) {
  Serial.print("[COIN IN] Recognized: ");
  Serial.println(getCoinTypeName(coin));

  // Update Counters
  unsigned long coinValue = 0;
  switch (coin) {
    case COIN_10WON:  count10++;  coinValue = 10;  break;
    case COIN_50WON:  count50++;  coinValue = 50;  break;
    case COIN_100WON: count100++; coinValue = 100; break;
    case COIN_500WON: count500++; coinValue = 500; break;
    default: break;
  }
  totalAmount += coinValue;
  insertedAmount += coinValue;

  // Display Status
  Serial.print("Total: ");
  Serial.print(totalAmount);
  Serial.print(" KRW (10W:");
  Serial.print(count10);
  Serial.print(" | 50W:");
  Serial.print(count50);
  Serial.print(" | 100W:");
  Serial.print(count100);
  Serial.print(" | 500W:");
  Serial.print(count500);
  Serial.println(")");

  // Servo Routing according to Coin Type
  if (coin == COIN_500WON || coin == COIN_100WON) {
    servo1.write(45);
    servo2.write(45);
  } else {
    servo1.write(135);
    servo2.write(135);
  }

  delay(1200); // Wait for coin to drop into bin

  // Reset Servos to rest position
  servo1.write(90);
  servo2.write(90);

  // Check whether the current purchase is now fully paid
  if (selectedItem != ITEM_NONE) {
    unsigned long price = (selectedItem == ITEM_A) ? ITEM_A_PRICE : ITEM_B_PRICE;
    if (insertedAmount >= price) {
      dispenseItem();
    } else {
      Serial.print(">> Balance: ");
      Serial.print(insertedAmount);
      Serial.print(" / ");
      Serial.print(price);
      Serial.println(" KRW");
    }
  }
}

void setup() {
  Serial.begin(9600);

  sensors.begin();
  servo1.attach(PIN_SERVO1);
  servo2.attach(PIN_SERVO2);

  pinMode(PIN_SELECT_A, INPUT_PULLUP);
  pinMode(PIN_SELECT_B, INPUT_PULLUP);

  Serial.println("==============================================");
  Serial.println(" 3-Sensor Smart Coin Classification System ");
  Serial.println("==============================================");
}

void loop() {
  checkItemSelection();

  // Read all 3 sensors from photo
  float distMM = sensors.readFilteredDistanceMM(3);
  bool isObstacle = sensors.isObstacleDetected();
  int lightLevel = sensors.readLightLevel();

  // Print Real-Time Telemetry
  Serial.print("HC-SR04: ");
  Serial.print(distMM);
  Serial.print("mm | IR Obstacle: ");
  Serial.print(isObstacle ? "OBJECT" : "CLEAR");
  Serial.print(" | LDR Light: ");
  Serial.println(lightLevel);

  /*
    Multi-Sensor Trigger System:
    1. IR Obstacle Sensor: Detects hand/coin approaching the input slot entrance
    2. LDR Light Sensor: Detects coin entering/blocking the internal light pathway
    3. HC-SR04 Ultrasonic Sensor: Measures coin size/height for classification
  */

  if (isObstacle || lightLevel < LIGHT_COVER_THRESHOLD) {
    Serial.println(">> Entrance Triggered! Scanning coin size...");

    // Wait a brief moment for coin to position under ultrasonic sensor
    delay(150);
    distMM = sensors.readFilteredDistanceMM(5);
    CoinType coin = classifyCoin(distMM);

    if (coin != COIN_NONE) {
      processCoinSorting(coin);
    } else {
      Serial.println(">> Object passed through without classification.");
    }

    delay(500); // Cooldown to avoid double counting
  }

  delay(100);
}
