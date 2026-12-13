const int redPin = 10;
const int yellowPin = 9;
const int greenPin = 8;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  
  Serial.begin(9600);
  Serial.println("traffic light just started");
}

void loop() { 
  setLights(LOW, LOW, HIGH);
  runCountdown("GREEN, GO! - 10");
  
  setLights(LOW,HIGH, LOW);
  runCountdown("YELLOW! - 3");

  setLights(LOW, LOW, HIGH);
  runCountdown("RED! - 10");
  
}

void setLights(int redState, int yellowState, int greenState){
  digitalWrite(redPin, redState);
  digitalWrite(yellowPin, yellowState);
  digitalWrite(greenPin, greenState);
}

void runCountdown(String label, int seconds){
   for (int i = seconds; i > 0; i--) {
    Serial.print(label);
    Serial.print(" | Time remaining: ");
    Serial.print(i);
    Serial.println("s");
    delay(1000);
  }
}

