#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <HX711_ADC.h>

// preparing the tare pin
int tare_pin = 7;
// preparing the LCD and HX711ADC
LiquidCrystal_I2C lcd(0x27, 16, 2);
HX711_ADC LoadCell(3, 2);

void setup() {
  pinMode(tare_pin, INPUT_PULLUP);
  Serial.begin(115200);
  lcd.init();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  LoadCell.begin(); // start the scale
  LoadCell.setCalFactor(100); // set calibration factor


}

void loop() {
LoadCell.update(); // Fetch continous update from the sensor
float i = LoadCell.getData();

Serial.print("Weight");
Serial.print(i);
Serial.println("g");

lcd.setCursor(0, 0);
lcd.print("Weight in grams:");
lcd.setCursor(0, 1);
lcd.print(i);

// set the button
if (digitalRead(tare_pin) == LOW) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Callibrating.....");
  LoadCell.start(1000);
  lcd.clear();
}
delay(100);
}
