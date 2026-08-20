#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

class SensorManager {
private:
  int trigPin;
  int echoPin;
  int irPin;
  int ldrPin;

public:
  SensorManager(int trig, int echo, int ir, int ldr)
    : trigPin(trig), echoPin(echo), irPin(ir), ldrPin(ldr) {}

  void begin() {
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    pinMode(irPin, INPUT);
    pinMode(ldrPin, INPUT);
  }

  // 1. HC-SR04 Ultrasonic Distance Sensor (returns distance in mm with multi-sampling)
  float readFilteredDistanceMM(int samples = 5) {
    float total = 0;
    int validCount = 0;

    for (int i = 0; i < samples; i++) {
      digitalWrite(trigPin, LOW);
      delayMicroseconds(2);
      digitalWrite(trigPin, HIGH);
      delayMicroseconds(10);
      digitalWrite(trigPin, LOW);

      long duration = pulseIn(echoPin, HIGH, 20000); // 20ms timeout
      if (duration > 0) {
        float mm = (duration * 0.343) / 2.0;
        total += mm;
        validCount++;
      }
      delay(2);
    }

    if (validCount == 0) return -1.0;
    return total / validCount;
  }

  // 2. IR Obstacle Sensor (Returns true when object is in front of sensor)
  // FC-51 IR obstacle modules typically output LOW when object is detected.
  bool isObstacleDetected() {
    return digitalRead(irPin) == LOW;
  }

  // 3. HW-483 LDR Light Sensor (Returns analog brightness value 0~1023)
  // Lower value = Darker (e.g. coin covering sensor inside slot), Higher value = Brighter
  int readLightLevel() {
    return analogRead(ldrPin);
  }
};

#endif // SENSORS_H
