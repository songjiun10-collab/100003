#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <Arduino.h>
#include <Servo.h>

class ServoController {
private:
  Servo servo;
  int pin;
  int currentAngle;

public:
  ServoController() : pin(-1), currentAngle(90) {}

  void attach(int servoPin) {
    pin = servoPin;
    servo.attach(pin);
    write(90); // Default home position
  }

  void write(int angle) {
    angle = constrain(angle, 0, 180);
    currentAngle = angle;
    servo.write(currentAngle);
  }

  int getAngle() const {
    return currentAngle;
  }
};

#endif // SERVO_CONTROLLER_H
