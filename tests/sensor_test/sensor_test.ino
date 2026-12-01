// SENSOR TESTI - Serial Monitor'u ac (9600 baud)
// Mesafe, alev, PIR ve su degerlerini yazar.
// Her saniye sirayla: LED kirmizi -> yesil -> mavi -> buzzer, servo da hareket eder.
#include <Servo.h>
Servo scanner;

const int TRIG = A0, ECHO = A1;
const int FLAME = 4, PIR = 12, WATER = A3;
const int BUZZER = 13;
const int LED_R = A2, LED_G = A4, LED_B = A5;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(FLAME, INPUT); pinMode(PIR, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED_R, OUTPUT); pinMode(LED_G, OUTPUT); pinMode(LED_B, OUTPUT);
  scanner.attach(11);
}

void loop() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long cm = pulseIn(ECHO, HIGH, 25000) / 58;   // 0 = yanit yok

  Serial.print("Mesafe: ");  Serial.print(cm);
  Serial.print(" cm | Alev: "); Serial.print(digitalRead(FLAME));
  Serial.print(" | PIR: ");   Serial.print(digitalRead(PIR));
  Serial.print(" | Su: ");    Serial.println(analogRead(WATER));

  int t = (millis() / 1000) % 4;
  digitalWrite(LED_R, t == 0);
  digitalWrite(LED_G, t == 1);
  digitalWrite(LED_B, t == 2);
  digitalWrite(BUZZER, t == 3);
  scanner.write(t == 1 ? 150 : (t == 2 ? 30 : 90));

  delay(200);
}
