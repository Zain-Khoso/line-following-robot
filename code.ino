// code.inc - File containing all the code that goes into Line Follower Robot's Arduino Uno.  

// Helping Constants.
#define EN_A 5 // PWD 1
#define EN_B 6 // PWD 2

#define IN_1 8 // Left Motors Controls
#define IN_2 7

#define IN_3 4 // Right Motors Controls
#define IN_4 2

#define IR_LEFT A0 // Left Sensor
#define IR_RIGHT A1 // Right Sensor

// Variables
int basePower = 150;  // 0-255
int rightPowerTrim = 22.353;

// Arduino Setup Function - Runs once at the very start.
void setup() {
  pinMode(EN_A, OUTPUT);
  pinMode(EN_B, OUTPUT);
  
  pinMode(IN_1, OUTPUT);
  pinMode(IN_2, OUTPUT);
  pinMode(IN_3, OUTPUT);
  pinMode(IN_4, OUTPUT);

  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);
}


// Function to handle the actual logic of the car's movement.
// negative = reverse, positive = forward
void drive(int right_speed, int left_speed) {
  digitalWrite(IN_1, right_speed > 0);
  digitalWrite(IN_2, right_speed < 0);
  digitalWrite(IN_3, left_speed > 0);
  digitalWrite(IN_4, left_speed < 0);

  analogWrite(EN_A, abs(right_speed));
  analogWrite(EN_B, abs(left_speed));
}

// Function to be called repeatedly while the car is running.
void loop() {
  bool line_on_right = digitalRead(IR_RIGHT);
  bool line_on_left = digitalRead(IR_LEFT);

  if (!line_on_right && !line_on_left)      drive(basePower - rightPowerTrim, basePower); // Forward
  else if (line_on_right && !line_on_left)  drive(0, basePower);                          // Turn Right
  else if (!line_on_right && line_on_left)  drive(basePower - rightPowerTrim, 0);         // Turn Left
  else                                      drive(0, 0);                                  // Stop
}
