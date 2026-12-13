#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  //x, y axis
  lcd.setCursor(1,0);
  lcd.print("==========");

  lcd.clear();
  
  lcd.setCursor(1, 0);
  lcd.print("anda memasuki");

  lcd.setCursor(1, 1);
  lcd.print("zona ganjil genap");
  delay(1000);
}



void loop() {
  lcd.clear();
  lcd.setCursor(1, 0);
  lcd.print("dalam 10 KM");

  lcd.setCursor(1, 1);
  lcd.print("dari Tangerang");
  delay(1000);
}
