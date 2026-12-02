// code.inc - File containing all the code that goes into Line Follower Robot's Arduino Uno.  

// Helping Constants.
#define EN_A 1
#define EN_B 2
#define IN_1 3
#define IN_2 4
#define IN_3 5
#define IN_4 6
#define IR_R 7
#define IR_L 8

// Variables
int baseSpeed = 150;  // 0-255

// Arduino Setup Function - Runs once at the very start.
void setup() {
  pinMode(IR_R, INPUT);
  pinMode(IR_L, INPUT);
  
  pinMode(EN_A, OUTPUT);
  pinMode(EN_B, OUTPUT);
  
  pinMode(IN_1, OUTPUT);
  pinMode(IN_2, OUTPUT);
  pinMode(IN_3, OUTPUT);
  pinMode(IN_4, OUTPUT);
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
  bool line_on_right = digitalRead(IR_R);
  bool line_on_left = digitalRead(IR_L);

  if (!line_on_right && !line_on_left)      drive(baseSpeed, baseSpeed);    // Forward
  else if (line_on_right && !line_on_left)  drive(-baseSpeed, baseSpeed);   // Turn Right
  else if (!line_on_right && line_on_left)  drive(baseSpeed, -baseSpeed);   // Turn Left
  else                                      drive(0, 0);                    // Stop
}