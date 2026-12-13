
const int irpin = 2; // output pin
int objectCount = 0; // counts detections
bool lastDetected = false;


void setup() {
  pinMode(irpin, OUTPUT);
  Serial.begin(9600);

}

void loop() {
  bool isDetected = (digitalRead(irpin) == LOW);

  //Detect transition from HIGH(no object) to LOW(object detected)
 
    if (isDetected && !lastDetected) {
      objectCount++;
      Serial.print("Count;");
      Serial.println(objectCount);
      updateDisplay();
      delay(80);
    }
  
  lastDetected = isDetected;
  }
