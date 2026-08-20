#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

// Arduino Digital Pin Allocations
#define PIN_ULTRASONIC_TRIG 2  // HC-SR04 Trig
#define PIN_ULTRASONIC_ECHO 3  // HC-SR04 Echo
#define PIN_IR_OBSTACLE     4  // IR Obstacle Sensor DO (Digital Output)
#define PIN_SERVO1          5  // MG996R #1 (Sorting Gate A)
#define PIN_SERVO2          6  // MG996R #2 (Sorting Gate B / Dispenser)
#define PIN_SELECT_A        7  // Item A select button (active LOW, wired with INPUT_PULLUP)
#define PIN_SELECT_B        8  // Item B select button (active LOW, wired with INPUT_PULLUP)

// Arduino Analog Pin Allocation
#define PIN_LDR_ANALOG      A0 // HW-483 CdS Light Sensor Analog Signal

#endif // PIN_CONFIG_H
