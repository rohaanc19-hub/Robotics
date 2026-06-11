int m11 = D0;
int m12 = D1;
int m21 = D2;
int m22 = D3;
int en1 = D5;
int en2 = D6;
int squareCount = 0;

void setup() {
  pinMode(m11, OUTPUT);
  pinMode(m12, OUTPUT);
  pinMode(m21, OUTPUT);
  pinMode(m22, OUTPUT);
  pinMode(en1, OUTPUT);
  pinMode(en2, OUTPUT);
}

void moveForward() {
  analogWrite(en1, 200);
  analogWrite(en2, 200);
  digitalWrite(m11, HIGH);
  digitalWrite(m12, LOW);
  digitalWrite(m21, HIGH);
  digitalWrite(m22, LOW);
}

void turnRight() {
  analogWrite(en1, 60);
  analogWrite(en2, 0);
  digitalWrite(m11, HIGH);
  digitalWrite(m12, LOW);
  digitalWrite(m21, LOW);
  digitalWrite(m22, LOW);
}

void stopMotors() {
  analogWrite(en1, 0);
  analogWrite(en2, 0);
  digitalWrite(m11, LOW);
  digitalWrite(m12, LOW);
  digitalWrite(m21, LOW);
  digitalWrite(m22, LOW);
}

void loop() {
  if (squareCount < 5) {
    for (int i = 0; i < 4; i++) {
      moveForward();
      delay(5000);

      stopMotors();
      delay(200);

      turnRight();
      delay(150);      // ← Start here, increase by 50 each upload until 90°

      stopMotors();
      delay(200);
    }
    squareCount++;
  } else {
    stopMotors();
  }
}
