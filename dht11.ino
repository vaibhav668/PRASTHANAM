#include <LiquidCrystal.h>
#include <DHT.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

// DHT setup
#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  lcd.begin(16, 2);
  dht.begin();

  Serial.begin(9600);

  lcd.print("DHT11 System");
  delay(2000);
  lcd.clear();
}

void loop() {
  float humidity = dht.readHumidity();
  float temp = dht.readTemperature();

  // Check if failed
  if (isnan(humidity) || isnan(temp)) {
    Serial.println("Failed to read from DHT!");
    lcd.setCursor(0,0);
    lcd.print("Sensor Error   ");
    return;
  }

  // Serial Output
  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" C  ");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  // LCD Output
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp);
  lcd.print(" C   ");

  lcd.setCursor(0, 1);
  lcd.print("Hum: ");
  lcd.print(humidity);
  lcd.print(" %   ");

  delay(2000);
}