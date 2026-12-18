#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  dht.begin();

  lcd.setCursor(0, 0);
  lcd.print("Pornire DHT11...");
  delay(1500);
  lcd.clear();
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(t) || isnan(h)) {
    Serial.println("Eroare la citirea DHT11");
    lcd.setCursor(0, 0);
    lcd.print("Eroare senzor   ");
    lcd.setCursor(0, 1);
    lcd.print("Verifica pinii  ");
    delay(2000);
    return;
  }

  Serial.print("Temp: ");
  Serial.print(t, 1);
  Serial.print(" C | Umid: ");
  Serial.print(h, 0);
  Serial.println("%");

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(t, 1);
  lcd.print((char)223); 
  lcd.print("C   ");

  lcd.setCursor(0, 1);
  lcd.print("Umid: ");
  lcd.print(h, 0);
  lcd.print(" %     ");

  delay(2000);
}