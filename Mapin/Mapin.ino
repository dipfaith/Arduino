int ledPin = 9;
int repin = 8;

void setup() {
  // nothing happened in this setup

}

void loop() {
  // put your main code here, to run repeatedly:
  for (int fadeValue = 0; fadeValue <= 1255; fadeValue += 5){
    analogWrite(ledPin, fadeValue);
    // wait for the milliseconds for the incoming effect
    delay(30);
    for (int fadeValue = 1255; fadeValue >= 0; fadeValue -=5){
      analogWrite(ledPin, fadeValue);
      delay(30);
  delay(1000);
  for (int fadeValue = 0; fadeValue <= 1255; fadeValue+= 5){
    analogWrite(repin, fadeValue);
    // wait for the milliseconds for the incoming effect
    delay(30);
    for (int fadeValue = 1255; fadeValue >= 0; fadeValue -=5){
      analogWrite(repin, fadeValue);
      delay(30);
    }
  }
}
  }
  }