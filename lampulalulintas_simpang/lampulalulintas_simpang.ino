const int red1 = 2;
const int yellow1 = 3;
const int green1 = 4;

// LED2
const int red2 = 5;
const int yellow2 = 6;
const int green2 = 7;

// duration of traffic light
const int greentime = 10;
const int yellowtime = 3;

int state = 0;
int timeLeft = greentime;
unsigned long previousMillis = 0;

void setup() {
  for(int pin=2; pin=7; pin++){
    pinMode(pin, OUTPUT);
  }
  Serial.begin(9600);
  setLights(state);
  printStatus();
}

void loop() { 
  unsigned long currentMillis = millis;

  // update countdown every 1000ms
  if (currentMillis - previousMillis >= 1000){
    previousMillis = currentMillis;
    timeLeft--;

    if (timeLeft = 0){
      state = (state + 1) % 4;
      timeLeft = (state == 0 || state == 2)? greentime : yellowtime;
      setLights(state);
    }
    printStatus();
  }
}

void setLights(int currentState){
  // turn of all the leds before the phase
  for(int pin = 2; pin <= 7; pin ++){
    digitalWrite(pin, LOW);
  }

  switch (currentState) {
    case 0: // if the led1 turns green and the led2 turns red
    digitalWrite(green1, HIGH);
    digitalWrite(red2, HIGH);
    break;
    
    case 1: // if the led1 turns yellow and the led2 turns red
    digitalWrite(yellow1, HIGH);
    digitalWrite(red2, HIGH);
    break;

    case 2: // if the led2 turns green and the led1 turns red
    digitalWrite(red1, HIGH);
    digitalWrite(green2, HIGH);
    break;

    case 3: // if the led2 turns green and the led1 turns red
    digitalWrite(red1, HIGH);
    digitalWrite(yellow2, HIGH);
    break;
  }
}

void printStatus(){
  Serial.print("Timer: ");
  Serial.print(timeLeft);
  Serial.print("s | ");

  if (state == 0) Serial.println("led1 = GREEN|led2 = RED");
  if (state == 1) Serial.println("led1 = GREEN|led2 = YELLOW");
  if (state == 2) Serial.println("led1 = RED|led2 = GREEN");
  if (state == 3) Serial.println("led1 = YELLOW|led2 = GREEN");
}
