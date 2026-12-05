// code.inc - File containing all the code that goes into Line Follower Robot's Arduino Uno.  

// Helping Constants.
#define EN_A 5 // PWD 1
#define EN_B 6 // PWD 2

#define IN_1 8 // Left Motors Controls
#define IN_2 7

#define IN_3 4 // Right Motors Controls
#define IN_4 2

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
}

// Function to be called repeatedly while the car is running.
void loop() {
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);

  analogWrite(EN_A, basePower - rightPowerTrim);
  analogWrite(EN_B, basePower);
}
