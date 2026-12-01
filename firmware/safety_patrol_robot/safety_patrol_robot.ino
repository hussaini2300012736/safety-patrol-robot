/*
  Safety Patrol Robot - Arduino Uno + L298N + HC-06 + 4 motor
  Komutlar (telefondan, Serial Bluetooth Terminal):
    F ileri | B geri | L sol | R sag | S dur
    A otonom mod | G gozetleme (guard) modu | M manuel mod
  Alarmlar (alev, su, engel) surus komutlarindan once gelir.
*/
#include <SoftwareSerial.h>
#include <Servo.h>

// ================= PINLER =================
const int BT_RX = 2;          // Arduino RX  <- HC-06 TX
const int BT_TX = 3;          // Arduino TX  -> HC-06 RX (1k/2k bolucu ile)
const int ENA = 5, ENB = 6;   // PWM hiz pinleri (ENA sol, ENB sag)
const int IN1 = 7, IN2 = 8;   // sol motorlar
const int IN3 = 9, IN4 = 10;  // sag motorlar
const int TRIG = A0, ECHO = A1;
const int SERVO_PIN = 11;
const int PIR_PIN = 12;
const int BUZZER = 13;        // aktif buzzer
const int FLAME_PIN = 4;
const int WATER_PIN = A3;
const int LED_R = A2, LED_G = A4, LED_B = A5;

// ================= AYARLAR (test ederken degistir) =================
const bool COMMON_ANODE = false;     // RGB LED ortak ucu 5V ise true yap
const int  FLAME_ACTIVE = LOW;       // cogu alev modulu alev gorunce LOW verir
const int  WATER_THRESHOLD = 300;    // su sensoru esigi (0-1023), Serial Monitor'dan ayarla
const int  DRIVE_SPEED = 220;        // 0-255
const int  TURN_SPEED = 255;
const int  STOP_DIST = 20;           // cm, manuel modda otomatik fren
const int  AUTO_DIST = 25;           // cm, otonom modda engel mesafesi
const int  LEFT_ANGLE = 150;         // servo sola bakis (ters donuyorsa 30 ile degistir)
const int  RIGHT_ANGLE = 30;
const int  CENTER_ANGLE = 90;
const unsigned long PIR_WARMUP = 30000;  // PIR acilista 30 sn isinir

// ================= NESNELER VE DURUM =================
SoftwareSerial bt(BT_RX, BT_TX);
Servo scanner;

enum Mode { MODE_MANUAL, MODE_AUTO, MODE_GUARD };
enum AutoState { A_FWD, A_LOOK_L, A_LOOK_R, A_TURN };

Mode mode = MODE_MANUAL;
char cmd = 'S';                 // manuel modda son komut
AutoState autoState = A_FWD;
unsigned long autoT = 0;
int distL = 400, distR = 400;
char turnCmd = 'L';
unsigned long turnTime = 0;

int distance = 400;             // son olculen mesafe (cm)
unsigned long lastDistT = 0;

bool fireOn = false, waterOn = false;
bool prevFire = false, prevWater = false;
unsigned long buzzUntil = 0;
unsigned long lastMotion = 0;

// ================= LED =================
void setColor(bool r, bool g, bool b) {
  if (COMMON_ANODE) { r = !r; g = !g; b = !b; }
  digitalWrite(LED_R, r);
  digitalWrite(LED_G, g);
  digitalWrite(LED_B, b);
}

// ================= MOTORLAR =================
// l, r: 1 ileri, -1 geri, 0 dur
void drive(int l, int r, int spd) {
  digitalWrite(IN1, l > 0);
  digitalWrite(IN2, l < 0);
  analogWrite(ENA, l != 0 ? spd : 0);
  digitalWrite(IN3, r > 0);
  digitalWrite(IN4, r < 0);
  analogWrite(ENB, r != 0 ? spd : 0);
}

void move(char c) {
  switch (c) {
    case 'F': drive(1, 1, DRIVE_SPEED); break;
    case 'B': drive(-1, -1, DRIVE_SPEED); break;
    case 'L': drive(-1, 1, TURN_SPEED); break;   // yerinde sola don
    case 'R': drive(1, -1, TURN_SPEED); break;   // yerinde saga don
    default:  drive(0, 0, 0); break;
  }
}

// ================= MESAFE =================
int readDistance() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long d = pulseIn(ECHO, HIGH, 25000);
  if (d == 0) return 400;       // yanit yok = onde engel yok
  return d / 58;
}

// 80 ms'de bir olcer (surekli olcmeyelim)
void updateDistance() {
  if (millis() - lastDistT >= 80) {
    distance = readDistance();
    lastDistT = millis();
  }
}

// ================= MOD YONETIMI =================
void resetAuto() {
  autoState = A_FWD;
  scanner.write(CENTER_ANGLE);
  distance = 400;
  lastDistT = 0;                // hemen yeni olcum yap
}

void setMode(Mode m) {
  mode = m;
  cmd = 'S';
  move('S');
  resetAuto();
}

void readBluetooth() {
  while (bt.available()) {
    char c = toupper(bt.read());
    switch (c) {
      case 'F': case 'B': case 'L': case 'R': case 'S':
        if (mode != MODE_MANUAL) setMode(MODE_MANUAL);
        cmd = c;
        if (c == 'F') { distance = 400; lastDistT = 0; }  // taze olcum zorla
        break;
      case 'A': setMode(MODE_AUTO);   bt.println("AUTO MODE");   break;
      case 'G': setMode(MODE_GUARD);  bt.println("GUARD MODE");  break;
      case 'M': setMode(MODE_MANUAL); bt.println("MANUAL MODE"); break;
    }
  }
}

// ================= ALARMLAR =================
void checkHazards() {
  fireOn  = (digitalRead(FLAME_PIN) == FLAME_ACTIVE);
  waterOn = (analogRead(WATER_PIN) > WATER_THRESHOLD);

  if (fireOn && !prevFire)   bt.println("FIRE DETECTED");
  if (waterOn && !prevWater) bt.println("WATER DETECTED");
  if (!fireOn && !waterOn && (prevFire || prevWater)) bt.println("ALERT CLEARED");

  prevFire = fireOn;
  prevWater = waterOn;
}

void updateLed(bool hazard) {
  if (hazard)                 setColor(1, 0, 0);   // kirmizi: alarm
  else if (mode == MODE_AUTO) setColor(0, 0, 1);   // mavi: otonom
  else if (mode == MODE_GUARD) setColor(1, 1, 0);  // sari: guard
  else                        setColor(0, 1, 0);   // yesil: hazir/manuel
}

void updateBuzzer() {
  if (fireOn) digitalWrite(BUZZER, HIGH);                        // surekli
  else if (waterOn) digitalWrite(BUZZER, (millis() / 250) % 2);  // bip bip
  else if (millis() < buzzUntil) digitalWrite(BUZZER, HIGH);     // kisa ses
  else digitalWrite(BUZZER, LOW);
}

// ================= MODLAR =================
void runManual(bool hazard) {
  char c = cmd;
  // Alarm varken ileri ve donus engellenir, geri ve dur serbest
  if (hazard && (c == 'F' || c == 'L' || c == 'R')) c = 'S';

  // Otomatik fren: ileri giderken engel < 20 cm
  if (c == 'F') {
    updateDistance();
    if (distance < STOP_DIST) {
      c = 'S';
      cmd = 'S';
      buzzUntil = millis() + 400;
    }
  }
  move(c);
}

void runAuto(bool hazard) {
  if (hazard) {                 // alarm: dur, taramayi sifirla
    move('S');
    resetAuto();
    return;
  }

  unsigned long now = millis();
  switch (autoState) {
    case A_FWD:
      updateDistance();
      if (distance < AUTO_DIST) {
        move('S');
        scanner.write(LEFT_ANGLE);
        autoT = now;
        autoState = A_LOOK_L;
      } else {
        move('F');
      }
      break;

    case A_LOOK_L:              // servo sola donsun, bekle, olc
      if (now - autoT > 500) {
        distL = readDistance();
        scanner.write(RIGHT_ANGLE);
        autoT = now;
        autoState = A_LOOK_R;
      }
      break;

    case A_LOOK_R:
      if (now - autoT > 800) {
        distR = readDistance();
        scanner.write(CENTER_ANGLE);
        if (distL < STOP_DIST && distR < STOP_DIST) {
          turnCmd = 'L'; turnTime = 800;           // iki taraf da kapali: geri don
        } else {
          turnCmd = (distL > distR) ? 'L' : 'R';   // acik tarafa don
          turnTime = 450;
        }
        autoT = now;
        autoState = A_TURN;
      }
      break;

    case A_TURN:
      move(turnCmd);
      if (now - autoT > turnTime) {
        move('S');
        resetAuto();            // tekrar ileri
      }
      break;
  }
}

void runGuard() {
  move('S');
  if (millis() > PIR_WARMUP && digitalRead(PIR_PIN) == HIGH &&
      millis() - lastMotion > 3000) {
    lastMotion = millis();
    buzzUntil = millis() + 2000;
    bt.println("MOTION DETECTED");
  }
}

// ================= SETUP / LOOP =================
void setup() {
  Serial.begin(9600);
  bt.begin(9600);

  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(FLAME_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED_R, OUTPUT); pinMode(LED_G, OUTPUT); pinMode(LED_B, OUTPUT);

  scanner.attach(SERVO_PIN);
  scanner.write(CENTER_ANGLE);

  move('S');
  setColor(0, 1, 0);            // yesil: hazir, Bluetooth bekliyor
  Serial.println("Robot hazir");
}

void loop() {
  readBluetooth();
  checkHazards();
  bool hazard = fireOn || waterOn;

  if (mode == MODE_MANUAL)    runManual(hazard);
  else if (mode == MODE_AUTO) runAuto(hazard);
  else                        runGuard();

  updateLed(hazard);
  updateBuzzer();
}
