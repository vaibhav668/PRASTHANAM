#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo
Servo myServo;

// Keypad
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Pins
int buzzer = 11;
int greenLED = 12;
int redLED = 13;

// Password
String correctPassword = "1234";
String enteredPassword = "";

int attempts = 0;
bool locked = false;

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(buzzer, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  myServo.attach(10);
  myServo.write(0); // locked position

  lcd.setCursor(0,0);
  lcd.print("Enter Password");
}

void loop() {

  if (locked) {
    digitalWrite(buzzer, HIGH);
    lcd.setCursor(0,0);
    lcd.print("Attempts Over   ");
    lcd.setCursor(0,1);
    lcd.print("Press 1 to stop");

    char key = keypad.getKey();
    if (key == '1') {
      digitalWrite(buzzer, LOW);
      locked = false;
      attempts = 0;
      lcd.clear();
      lcd.print("Reset System");
      delay(1000);
      lcd.clear();
      lcd.print("Enter Password");
    }
    return;
  }

  char key = keypad.getKey();

  if (key) {
    lcd.setCursor(0,1);
    enteredPassword += key;
    lcd.print(enteredPassword);

    if (enteredPassword.length() == 4) {

      if (enteredPassword == correctPassword) {
        // SUCCESS
        lcd.clear();
        lcd.print("Access Granted");

        digitalWrite(greenLED, HIGH);
        myServo.write(90); // open lock

        delay(3000);

        digitalWrite(greenLED, LOW);
        myServo.write(0); // close lock

        lcd.clear();
        lcd.print("Enter Password");

        attempts = 0;
      } else {
        // WRONG
        lcd.clear();
        lcd.print("Wrong Password");

        digitalWrite(redLED, HIGH);
        delay(1000);
        digitalWrite(redLED, LOW);

        attempts++;

        if (attempts >= 3) {
          locked = true;
        }

        lcd.clear();
        lcd.print("Try Again");
        delay(1000);
        lcd.clear();
        lcd.print("Enter Password");
      }

      enteredPassword = "";
    }
  }
}


