// 3H Robot - In-Pipe Inspection Robot (Arduino Uno, control unit)
// Receives the 4 ultrasonic distances from the Mega and shows them on a 16x2 I2C LCD.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);  // Set the LCD address to 0x3F for a 16 chars and 2 line display

void setup() {
  Serial.begin(9600);
   lcd.init();                      // Initialize the LCD
  lcd.backlight();
  lcd.print("DF:     DB:     ");      // Print the initial text on the LCD
  lcd.setCursor(0, 1);
  lcd.print("DL:     DR:     ");
  Wire.begin();                    // Initialize I2C communication 
}

void loop() {
  if (Serial.available() > 0) {
    String data = Serial.readStringUntil('\n');
    int values[4] = {0, 0, 0, 0};  // front, back, left, right
    int index = 0;
    int start = 0;
    for (int i = 0; i < data.length() && index < 3; i++) {
      if (data.charAt(i) == ',') {
        values[index] = data.substring(start, i).toInt();
        index++;
        start = i + 1;
      }
    }
    lcd.setCursor(0, 0);
    lcd.print("DF:     DB:     ");      // Print the initial text on the LCD
    lcd.setCursor(0, 1);
    lcd.print("DL:     DR:     ");
    values[index] = data.substring(start).toInt();
    lcd.setCursor(4, 0);
    lcd.print(values[0]);
    lcd.setCursor(12, 0);
    lcd.print(values[1]);
    lcd.setCursor(4, 1);
    lcd.print(values[2]);
    lcd.setCursor(12, 1);
    lcd.print(values[3]);
  }
}
