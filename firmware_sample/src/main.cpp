#include <Arduino.h>
#include <Servo.h>
#include <AccelStepper.h>

//
// ===== Servo =====
//
const int servoPins[8] = {22, 26, 27, 28, 15, 14, 16, 17};
Servo servos[8];

//
// ===== Stepper =====
//
#define STEPS_PER_REV 4096

AccelStepper stepper1(AccelStepper::HALF4WIRE, 21, 19, 20, 18);
AccelStepper stepper2(AccelStepper::HALF4WIRE, 10, 12, 11, 13);
AccelStepper stepper3(AccelStepper::HALF4WIRE, 9, 7, 8, 6);
AccelStepper stepper4(AccelStepper::HALF4WIRE, 5, 3, 4, 2);

AccelStepper* steppers[4] = {
  &stepper1,
  &stepper2,
  &stepper3,
  &stepper4
};

void setup() {

  Serial.begin(115200);

  //
  // Servo setup
  //
  for (int i = 0; i < 8; i++) {
    servos[i].attach(servoPins[i]);
    servos[i].write(90);
  }

  //
  // Stepper setup
  //
  for (int i = 0; i < 4; i++) {
    steppers[i]->setMaxSpeed(800);
    steppers[i]->setAcceleration(400);
  }
}

void runSteppers() {
  for (int i = 0; i < 4; i++) {
    steppers[i]->run();
  }
}

void loop() {

  //
  // ===== Servo motion =====
  //
  for (int angle = 0; angle <= 180; angle += 5) {

    for (int i = 0; i < 8; i++) {
      servos[i].write(angle);
    }

    for (int t = 0; t < 10; t++) {
      runSteppers();
      delay(5);
    }
  }

  for (int angle = 180; angle >= 0; angle -= 5) {

    for (int i = 0; i < 8; i++) {
      servos[i].write(angle);
    }

    for (int t = 0; t < 10; t++) {
      runSteppers();
      delay(5);
    }
  }

  //
  // ===== Stepper 1回転 =====
  //
  for (int i = 0; i < 4; i++) {
    steppers[i]->move(STEPS_PER_REV);
  }

  bool moving = true;

  while (moving) {

    moving = false;

    for (int i = 0; i < 4; i++) {
      steppers[i]->run();
      if (steppers[i]->distanceToGo() != 0) {
        moving = true;
      }
    }
  }

  delay(2000);
}