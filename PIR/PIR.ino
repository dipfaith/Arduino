// this is a PIR sensor

const int PIR = 2;
int motion();

void setup() {
  // put your setup code here, to run once:
  pinMode(PIR, OUTPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
  motion = digitalRead(PIR);
  
}
