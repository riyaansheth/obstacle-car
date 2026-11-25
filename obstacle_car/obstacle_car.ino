// Obstacle-avoiding 4WD car — HW-130 (Adafruit v1) shield, HC-SR04, SG90
#include <AFMotor.h>
#include <Servo.h>

#define TRIG A0
#define ECHO A1
#define SERVO_PIN 9        // servo is on SER2
#define SAFE_DIST 40       // cm — start reacting this far away
#define CRUISE_SPEED 190   // driving speed (0–255)
#define TURN_SPEED 255     // full power for turning (4WD needs it to skid)
#define TURN_TIME 550      // ms — longer = bigger turn
#define SWAP_SIDES false   // set true if it turns TOWARD the obstacle side

AF_DCMotor m1(1, MOTOR12_1KHZ), m2(2, MOTOR12_1KHZ),
           m3(3, MOTOR34_1KHZ), m4(4, MOTOR34_1KHZ);

// true = motor is wired backwards, flip it in software (verified on the car)
const bool FLIP1 = false, FLIP2 = true, FLIP3 = false, FLIP4 = true;

Servo eye;
int lastDist = 100;

uint8_t dir(uint8_t d, bool flip) {
  if (!flip || d == RELEASE) return d;
  return d == FORWARD ? BACKWARD : FORWARD;
}

void setSpeedAll(int s) { m1.setSpeed(s); m2.setSpeed(s); m3.setSpeed(s); m4.setSpeed(s); }

// Side A = M1+M2, side B = M3+M4
void setAll(uint8_t l, uint8_t r) {
  if (SWAP_SIDES) { uint8_t t = l; l = r; r = t; }
  m3.run(dir(l, FLIP3)); m4.run(dir(l, FLIP4));   // left side
  m1.run(dir(r, FLIP1)); m2.run(dir(r, FLIP2));   // right side
}

void forward()  { setAll(FORWARD, FORWARD); }
void backward() { setAll(BACKWARD, BACKWARD); }
void left()     { setAll(BACKWARD, FORWARD); }
void right()    { setAll(FORWARD, BACKWARD); }
void stopCar()  { setAll(RELEASE, RELEASE); }

// Active brake: short reverse kick, then release (motors otherwise coast)
void brake() {
  setSpeedAll(255);
  backward(); delay(90);
  stopCar();
}

int readOnce() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long d = pulseIn(ECHO, HIGH, 25000);   // ~4 m max
  if (d == 0) return -1;                 // no echo
  return d * 0.0343 / 2;
}

// Ignore bad readings instead of treating them as "all clear"
int getDist() {
  int d = readOnce();
  if (d <= 0 || d > 400) {
    d = readOnce();
    if (d <= 0 || d > 400) return lastDist < SAFE_DIST ? lastDist : 200;
  }
  lastDist = d;
  return d;
}

int look(int angle) {
  eye.write(angle);
  delay(350);
  getDist();            // throw away first reading after moving
  return getDist();
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  setSpeedAll(CRUISE_SPEED);
  eye.attach(SERVO_PIN);
  eye.write(90);
  delay(1000);
}

void loop() {
  int d = getDist();
  Serial.println(d);

  if (d > SAFE_DIST) {
    setSpeedAll(CRUISE_SPEED);
    forward();
  } else {
    brake();
    delay(150);
    setSpeedAll(CRUISE_SPEED);
    backward(); delay(250);
    stopCar();

    int rightD = look(20);
    int leftD  = look(160);
    eye.write(90); delay(250);
    Serial.print("R="); Serial.print(rightD); Serial.print(" L="); Serial.println(leftD);

    setSpeedAll(TURN_SPEED);
    if (leftD > rightD) left(); else right();
    delay(TURN_TIME);
    stopCar();
    delay(100);
  }
  delay(20);
}
