int Merah = 13;
int Kuning = 12;
int Hijau = 11;

void setup() {
  for (int pin=8; pin<=13; pin++){
    pinMode(pin, OUTPUT);
  }
}

void loop() {
  for (int pin=8; pin<=13; pin++){
    digitalWrite(pin, HIGH);
    delay(100);
    digitalWrite(pin, LOW);
  }
  delay(500);
}