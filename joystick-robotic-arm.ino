/*
 * Joystick-Controlled Robotic Arm
 * Arduino Mega + PCA9685 + 2x MG996R (continuous) + 2x SG90
 */
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// Joysticks
#define J1_X A0
#define J1_Y A1
#define J2_X A2
#define J2_Y A3

// LEDs, buzzer, reset button
#define GREEN_LED 7
#define BLUE_LED 8
#define RED_LED 10
#define BUZZER 11
#define RESET_BUTTON 12

// PCA9685 channels
#define MOTOR1 0
#define MOTOR2 1
#define ARM_SERVO 2
#define GRIPPER_SERVO 3

// Joystick centre readings
const int J1_X_CENTER = 507;
const int J1_Y_CENTER = 508;
const int J2_X_CENTER = 507;
const int J2_Y_CENTER = 508;

// MG996R calibrated stop pulses
const int MOTOR1_STOP = 1635;
const int MOTOR2_STOP = 1635;

// Set true to reverse a motor
const bool MOTOR1_REVERSE = false;
const bool MOTOR2_REVERSE = false;

const int DEAD_ZONE = 80;
const int MOTOR_RANGE = 180;

// SG90 positions and limits
int armPosition = 90;
int gripperPosition = 90;
const int ARM_MIN = 10, ARM_MAX = 170;
const int GRIPPER_MIN = 20, GRIPPER_MAX = 160;

const int STEP_SIZE = 3;
const unsigned long MOVE_INTERVAL = 20;
unsigned long lastMove = 0;

void servoPulse(uint8_t channel, int microseconds) {
  int ticks = (int)(microseconds * 4096.0 / 20000.0);
  pwm.setPWM(channel, 0, ticks);
}

void writeAngle(uint8_t channel, int angle) {
  angle = constrain(angle, 0, 180);
  servoPulse(channel, map(angle, 0, 180, 600, 2300));
}

bool isPushed(int reading, int center) {
  return abs(reading - center) > DEAD_ZONE;
}

// Pulse for a continuous rotation motor
int getMotorPulse(int reading, int center, int stopValue, bool reverseMotor) {
  if (!isPushed(reading, center)) return stopValue;

  int difference = reading - center;
  int speedValue = map(abs(difference), DEAD_ZONE, 512, 0, MOTOR_RANGE);
  speedValue = constrain(speedValue, 0, MOTOR_RANGE);

  if (difference < 0) speedValue = -speedValue;
  if (reverseMotor) speedValue = -speedValue;

  return stopValue + speedValue;
}

void stopMotors() {
  servoPulse(MOTOR1, MOTOR1_STOP);
  servoPulse(MOTOR2, MOTOR2_STOP);
}

void setLeds(bool green, bool blue, bool red) {
  digitalWrite(GREEN_LED, green);
  digitalWrite(BLUE_LED, blue);
  digitalWrite(RED_LED, red);
}

void resetArm() {
  stopMotors();
  armPosition = 90;
  gripperPosition = 90;
  writeAngle(ARM_SERVO, armPosition);
  writeAngle(GRIPPER_SERVO, gripperPosition);

  for (int i = 0; i < 5; i++) {
    setLeds(true, true, true);
    tone(BUZZER, 1000);
    delay(150);
    setLeds(false, false, false);
    noTone(BUZZER);
    delay(150);
  }
  setLeds(true, false, false);
}

void setup() {
  Serial.begin(9600);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RESET_BUTTON, INPUT_PULLUP);

  Wire.begin();
  pwm.begin();
  pwm.setPWMFreq(50);
  delay(500);

  stopMotors();
  writeAngle(ARM_SERVO, armPosition);
  writeAngle(GRIPPER_SERVO, gripperPosition);
  setLeds(true, false, false);

  Serial.println("Robotic Arm Ready!");
}

void loop() {
  if (digitalRead(RESET_BUTTON) == LOW) {
    delay(30);   // debounce
    if (digitalRead(RESET_BUTTON) == LOW) {
      resetArm();
      while (digitalRead(RESET_BUTTON) == LOW) delay(10);
    }
    return;
  }

  int j1x = analogRead(J1_X);
  int j1y = analogRead(J1_Y);
  int j2x = analogRead(J2_X);
  int j2y = analogRead(J2_Y);

  // Joystick 1: MG996R motors
  servoPulse(MOTOR1, getMotorPulse(j1x, J1_X_CENTER, MOTOR1_STOP, MOTOR1_REVERSE));
  servoPulse(MOTOR2, getMotorPulse(j1y, J1_Y_CENTER, MOTOR2_STOP, MOTOR2_REVERSE));

  bool moving = isPushed(j1x, J1_X_CENTER) || isPushed(j1y, J1_Y_CENTER) ||
                isPushed(j2x, J2_X_CENTER) || isPushed(j2y, J2_Y_CENTER);

  // Joystick 2: arm and gripper
  if (millis() - lastMove >= MOVE_INTERVAL) {
    lastMove = millis();

    if (isPushed(j2x, J2_X_CENTER))
      armPosition += (j2x > J2_X_CENTER) ? STEP_SIZE : -STEP_SIZE;
    if (isPushed(j2y, J2_Y_CENTER))
      gripperPosition += (j2y > J2_Y_CENTER) ? STEP_SIZE : -STEP_SIZE;

    armPosition = constrain(armPosition, ARM_MIN, ARM_MAX);
    gripperPosition = constrain(gripperPosition, GRIPPER_MIN, GRIPPER_MAX);

    writeAngle(ARM_SERVO, armPosition);
    writeAngle(GRIPPER_SERVO, gripperPosition);
  }

  // Red: gripper closed, Blue: moving, Green: idle
  if (gripperPosition <= 35)  setLeds(false, false, true);
  else if (moving)            setLeds(false, true, false);
  else                        setLeds(true, false, false);
}
