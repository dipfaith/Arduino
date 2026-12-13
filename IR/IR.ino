

void setup() {
  digitalWrite(7 , INPUT);
  digitalWrite(12 , INPUT);
  Serial.begin(9600);
}

void loop() {
  Serial.print("IRsensorip");
  Serial.println(digitalRead(12));
  if(digitalRead(7)== 0){
  digitalWrite(12, HIGH);
  }else{
    digitalWrite(12, LOW);
  }
  delay(200);
}
