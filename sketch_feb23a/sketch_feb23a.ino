#define potmeterSpeedPin A0 // Potentiometer for speed control
#define potmeterDirPin A1   // Potentiometer for direction control

// Defines pin numbers
const int stepPin = 5;
const int dirPin = 2;
const int enPin = 8;

float delayTime = 500; // Variable to control speed
int speedStartThreshold = 10; // Threshold for starting the motor (speed)
bool motorEnabled = false; // Tracks if the motor is enabled

void setup() {
  Serial.begin(9600);

  // Sets the pins as Outputs
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(enPin, OUTPUT);

  // Initialize pins to a safe state
  digitalWrite(stepPin, LOW);
  digitalWrite(dirPin, LOW);
  digitalWrite(enPin, HIGH); // Keep the motor disabled initially
}

void loop() {
  int speedValue = analogRead(potmeterSpeedPin); // Read the speed control potentiometer

  // Enable motor only if speedValue exceeds speedStartThreshold
  if (speedValue > speedStartThreshold) {
    if (!motorEnabled) {
      motorEnabled = true;
      digitalWrite(enPin, LOW); // Enable the motor
    }
    delayTime = map(speedValue, 0, 1023, 8000, 500); // Adjust for desired speed control
  } else {
    if (motorEnabled) {
      motorEnabled = false;
      digitalWrite(enPin, HIGH); // Disable the motor
    }
    return; // Skip the rest of the loop if the motor is disabled
  }

  // Determine the direction based on the direction potentiometer
  int dirValue = analogRead(potmeterDirPin); // Read the direction control potentiometer
  if (dirValue < 512) {
    digitalWrite(dirPin, LOW); // Set the direction
  } else {
    digitalWrite(dirPin, HIGH); // Set the direction
  }

  motorStep(1); // Move the stepper motor
}

void motorStep(int steps) {
  for (int x = 0; x < steps; x++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(delayTime);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(delayTime);
  }
}
