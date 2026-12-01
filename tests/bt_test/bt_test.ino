// BLUETOOTH TESTI - telefondan gelen harfi geri yollar
#include <SoftwareSerial.h>
SoftwareSerial bt(2, 3);   // RX = D2 (HC-06 TXD), TX = D3 (HC-06 RXD)

void setup() {
  Serial.begin(9600);
  bt.begin(9600);
  Serial.println("Hazir, telefondan bir harf gonder");
}

void loop() {
  if (bt.available()) {
    char c = bt.read();
    Serial.print("Geldi: ");
    Serial.println(c);
    bt.print("Aldim: ");
    bt.println(c);
  }
}
