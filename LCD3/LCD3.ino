#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // set the lcd address and numbers of rows and columns

String message = "Next stop: Bandara Soekarno-Hatta";

void setup() {
  lcd.init(); // initiallize LCD;
  lcd.backlight(); // backlight lcd
}

void loop() {
  for (int i = 0; i < message.length(); i++){
    lcd.clear();
    lcd.setCursor(0, 0);

    // print 16 characters starting from index i
    lcd.print(message.substring(i, i + 16));

    delay(350);
  }
  
}
