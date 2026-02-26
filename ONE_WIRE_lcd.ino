#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal_I2C.h>   //Library to control I2C LCD display

#define ONE_WIRE_BUS 2 //data pin

OneWire oneWire(ONE_WIRE_BUS);   //Creates a OneWire object on pin D2
DallasTemperature sensors(&oneWire);

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  sensors.begin();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Temp Monitor");
  delay(2000);
  lcd.clear();
}

void loop() {
  sensors.requestTemperatures();   //Sends command to DS18B20 to measure temp

  float tempC = sensors.getTempCByIndex(0);
  float tempF = sensors.getTempFByIndex(0);

  if (tempC == DEVICE_DISCONNECTED_C) {
    Serial.println("Sensor Error");

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Sensor Error");
    lcd.setCursor(0,1);
    lcd.print("Check Wiring");
  } 
  else {
                              
    Serial.print("Temperature: ");
    Serial.print(tempC);
    Serial.print(" °C | ");
    Serial.print(tempF);
    Serial.println(" °F");

    // ---- LCD FIX ----
    lcd.setCursor(0,0);
    lcd.print("Temp:        ");    // clear line

    lcd.setCursor(6,0);
    lcd.print(tempC, 2);        // 2 decimal places
    lcd.print((char)223);      // Prints degree symbol
    lcd.print("C");

    lcd.setCursor(0,1);
    lcd.print("                "); // clear line

    lcd.setCursor(0,1);     //Cursor reset
    lcd.print(tempF, 2);
    lcd.print((char)223);
    lcd.print("F");
  }

  delay(1000);
}
