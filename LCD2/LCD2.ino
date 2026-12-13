#include <Wire.h>
#include <LiquidCrystal_I2C.h>

int lcd_Columns = 16;
int lcd_Rows = 2;

LiquidCrystal_I2C lcd(0x27, 16, 2); // set the lcd address and numbers of rows and columns

String text = "Next Stop: ";
int speed_Adjust = 300; // speed of the text animation
int rest_Time = 400; // Resting the time of the text animation

int text_len; // Variable to save text length

void setup() {
  lcd.init(); // intiallizing the LCD
  lcd.backlight(); // turn on the lcd backlight
  lcd.clear(); // reset the lcd

  text_len = text.length(); // finding the number of characters in the text

}

void loop() {
  for (int j = 0; j < lcd_Rows; j++){
    for (int i = 0; i < (lcd_Columns - text_len + 1); i++){
      lcd.clear();
      lcd.setCursor(i, j);
      lcd.print(text);
      delay(speed_Adjust);
    }

    delay(rest_Time);

    for (int i = (lcd_Columns - text_len); i > -1; i--){
      lcd.clear();
      lcd.setCursor(i, j);
      lcd.print(text);
      delay(speed_Adjust);
    }
  }

}
