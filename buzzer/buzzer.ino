int buzzer = 8;

int melody []= {
  262, 262, 392, 392, 440, 440, 392,
  349, 349, 330, 330, 294, 294, 262
};

int durations []= {
    4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2
};

void setup() {
  // put your setup code here, to run once:
  pinMode(buzzer, OUTPUT);

  for (int i = 0; i < 14; i++) {

    int noteDuration = 1000 / durations[i];

    tone(buzzer, melody[i], noteDuration);

    delay(noteDuration * 1.3);

    noTone(buzzer);
 }
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(buzzer, HIGH);
  delay(1000);

  digitalWrite(buzzer, LOW);
  delay(1000);
}
