#include <Servo.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo servo1;

int trig = 3;
int echo = 4;
long duration;

void setup() {

  // lcd
  lcd.init();
  lcd.backlight();

lcd.setCursor(0, 0);
lcd.print("project radar");

lcd.setCursor(0, 1);
lcd.print("streak api");

// Ultrasonic
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

//Servo
servo1.attach(12);

}

void loop () {
// lcd
lcd.setCursor(0, 0);
lcd.print("project radar");

lcd.setCursor(0, 1);
lcd.print("streak api");

//Servo
servo1.attach(12);

  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  
  delayMicroseconds(10);
  
  digitalWrite(trig, LOW);
  duration = pulseIn(echo, HIGH, 30000);
  servo1.write(180);
  delay(1000);

  servo1.write(0);
  delay(1000);
}