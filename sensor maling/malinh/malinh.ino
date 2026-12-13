#include <LiquidCrystal_I2C.h>

const int MERAH = 5;
const int HIJAU = 4;

//buzzer
int buzzer =6;

// ULTRASONIC
const int trigPin = 8;
const int echoPin = 7;

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// measurement
long duration;
long distance;

void setup() {
lcd.init();
lcd.backlight();

pinMode(MERAH, INPUT);
pinMode(HIJAU, INPUT);
pinMode(buzzer, OUTPUT);
pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
Serial.begin(9600);
}

void loop() {

digitalWrite(trigPin, LOW);
delayMicroseconds(2);

digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);

// duration
duration = pulseIn(echoPin, HIGH);

// declare the distance
distance = duration * 0.034/2;

if (distance <= 20 && distance > 10){
digitalWrite(HIJAU, HIGH);
tone(buzzer, 300);
Serial.println("Object closer than 20");

lcd.setCursor(1, 0);
lcd.print("Object closer");
lcd.setCursor(2, 1);
lcd.print("than 20");
}else{
digitalWrite(HIJAU, LOW);
digitalWrite(buzzer, LOW);
  if (distance <= 10 && distance >= 0){
    digitalWrite(MERAH, HIGH);
    tone(buzzer, 200);
    Serial.println("Object closer than 10");
    
    lcd.clear();
    lcd.setCursor(1, 0);
    lcd.print("Object closer");
    lcd.setCursor(2, 1);
    lcd.print("than 10");
  }
digitalWrite(MERAH, LOW);
digitalWrite(buzzer, LOW);

}


//print distance to the serial monitor
Serial.println("Distance:");
Serial.println(distance);
Serial.println("cm ");
}

