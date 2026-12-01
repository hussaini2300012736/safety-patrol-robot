// MOTOR TESTI - tekerlekler havada olsun (aracin altina kutu koy)
const int ENA = 5, ENB = 6;
const int IN1 = 7, IN2 = 8, IN3 = 9, IN4 = 10;

// l, r: 1 ileri, -1 geri, 0 dur
void drive(int l, int r, int spd) {
  digitalWrite(IN1, l > 0);
  digitalWrite(IN2, l < 0);
  analogWrite(ENA, l != 0 ? spd : 0);
  digitalWrite(IN3, r > 0);
  digitalWrite(IN4, r < 0);
  analogWrite(ENB, r != 0 ? spd : 0);
}

void setup() {
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
}

void loop() {
  drive(1, 1, 220);   delay(2000);   // ileri
  drive(0, 0, 0);     delay(1000);   // dur
  drive(-1, -1, 220); delay(2000);   // geri
  drive(0, 0, 0);     delay(1000);   // dur
  drive(-1, 1, 255);  delay(1500);   // yerinde sola don
  drive(0, 0, 0);     delay(1000);   // dur
  drive(1, -1, 255);  delay(1500);   // yerinde saga don
  drive(0, 0, 0);     delay(3000);   // dur, sonra bastan
}
