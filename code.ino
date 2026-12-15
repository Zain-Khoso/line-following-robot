// Compile time constants
#define EN_A 5
#define EN_B 6

#define IN_1 2
#define IN_2 4
#define IN_3 7
#define IN_4 8

#define IR_LEFT   A0
#define IR_CENTER A1
#define IR_RIGHT  A2

// Runtime Constants
const int BASE_SPEED = 100;
const int FAST_SPEED = 100;
const int MED_INNER = -40;
const int PIVOT_SPEED = 140;
const int JUNCTION_SPEED = 80;
const int SEARCH_SPEED = 90; 
const int MIN_PWM = 60; 
const int rightPowerTrim = -22;

const unsigned long STRAIGHT_BOOST_MS = 300;
const unsigned long SEARCH_MS = 600;
const unsigned long FINISH_MS = 250;
const unsigned long BLACK_GLITCH_MS = 40;
const unsigned long BRAKE_MS = 150;
const unsigned long ARM_MS = 150;

// State Store
int lastPattern = -1;
unsigned long patternStart = 0;
int lastSide = 0;
bool searching = false;
unsigned long searchStart = 0;
unsigned long lastPrint = 0;
unsigned long allBlackSince = 0;
unsigned long lastAllBlackSeen = 0;
bool finished = false;
bool armed = false;

void setup() {
  pinMode(EN_A, OUTPUT);
  pinMode(EN_B, OUTPUT);
  
  pinMode(IN_1, OUTPUT);
  pinMode(IN_2, OUTPUT);
  pinMode(IN_3, OUTPUT);
  pinMode(IN_4, OUTPUT);

  pinMode(IR_LEFT, INPUT);
  pinMode(IR_CENTER, INPUT);
  pinMode(IR_RIGHT, INPUT);
}

// Handles movement of the robot accordingly with given aruguments.
// negative = reverse, positive = forward
void drive(int right_speed, int left_speed) {
  if (right_speed > 0) right_speed -= rightPowerTrim;
  else if (right_speed < 0) right_speed += rightPowerTrim;

  if (right_speed != 0 && abs(right_speed) < MIN_PWM) right_speed = (right_speed > 0) ? MIN_PWM : -MIN_PWM;
  if (left_speed != 0 && abs(left_speed) < MIN_PWM) left_speed = (left_speed  > 0) ? MIN_PWM : -MIN_PWM;

  right_speed = constrain(right_speed, -255, 255);
  left_speed  = constrain(left_speed,  -255, 255);

  digitalWrite(IN_1, right_speed > 0);
  digitalWrite(IN_2, right_speed < 0);
  digitalWrite(IN_3, left_speed > 0);
  digitalWrite(IN_4, left_speed < 0);

  analogWrite(EN_A, abs(right_speed));
  analogWrite(EN_B, abs(left_speed));
}

// Turns the robot
void pivot(int dir) {
  if (dir > 0) drive(-PIVOT_SPEED, PIVOT_SPEED);
  else drive(PIVOT_SPEED, -PIVOT_SPEED);
}

// Stops the bot.
void stopForever() {
  digitalWrite(IN_1, HIGH); 
  digitalWrite(IN_2, HIGH);
  digitalWrite(IN_3, HIGH); 
  digitalWrite(IN_4, HIGH);
  
  analogWrite(EN_A, 255);
  analogWrite(EN_B, 255);
  
  delay(BRAKE_MS);
  
  analogWrite(EN_A, 0);
  analogWrite(EN_B, 0);
  
  digitalWrite(IN_1, LOW); 
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, LOW); 
  digitalWrite(IN_4, LOW);
  
  finished = true;
}

// The brain of the robot. Decides where TO move.
void loop() {
  if (finished == true) return;
  bool L = digitalRead(IR_LEFT);
  bool C = digitalRead(IR_CENTER);
  bool R = digitalRead(IR_RIGHT);

  int pattern = (L << 2) | (C << 1) | R;
  unsigned long now = millis();

  if (pattern != lastPattern) {
    lastPattern = pattern;
    patternStart = now;
  }
  
  unsigned long held = now - patternStart;
  if (pattern != 0b000) searching = false;

  // Avoiding a stop at the very beginning.
  if (pattern == 0b010 && held > ARM_MS) armed = true;

  if (pattern == 0b111) {
    if (allBlackSince == 0) allBlackSince = now;
    lastAllBlackSeen = now;
  } else if (allBlackSince != 0 && now - lastAllBlackSeen > BLACK_GLITCH_MS) {
    allBlackSince = 0;
  }
  if (armed && allBlackSince != 0 && now - allBlackSince >= FINISH_MS) {
    stopForever();
    return;
  }

  // End detection
  if (pattern == 0b111) {
    if (allBlackSince == 0) allBlackSince = now;
    lastAllBlackSeen = now;
  } else if (allBlackSince != 0 && now - lastAllBlackSeen > BLACK_GLITCH_MS) {
    allBlackSince = 0;
  }

  if (allBlackSince != 0 && now - allBlackSince >= FINISH_MS) {
    stopForever();
    return;
  }

  switch (pattern) {
    // Straight
    case 0b010: { 
      lastSide = 0;
      int s = (held > STRAIGHT_BOOST_MS) ? FAST_SPEED : BASE_SPEED;
      drive(s, s);
      break;
    }
    // Gentle Left
    case 0b110:
      lastSide = -1;
      drive(BASE_SPEED, MED_INNER);
      break;
     // Gentle Right
    case 0b011:
      lastSide = 1;
      drive(MED_INNER, BASE_SPEED);
      break;
    // Sharp Left
    case 0b100:
      lastSide = -1;
      pivot(-1);
      break;
    // Sharp Right
    case 0b001: 
      lastSide = 1;
      pivot(1);
      break;
    // Junction
    case 0b111:
      drive(JUNCTION_SPEED, JUNCTION_SPEED);
      break;
    // Fail-safe
    case 0b101: 
      drive(JUNCTION_SPEED, JUNCTION_SPEED);
      break;
     // Line Lost
    case 0b000:
      if (lastSide == 0) {
        drive(BASE_SPEED, BASE_SPEED);
      } else {
        if (!searching) { 
          searching = true; 
          searchStart = now; 
        }
        
        if (now - searchStart < SEARCH_MS) pivot(lastSide);
        else drive(SEARCH_SPEED, SEARCH_SPEED);
      }
      break;
  }
}
