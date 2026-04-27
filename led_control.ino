int leds[] = {2, 3, 4, 5, 6};
int numLEDs = 5;
char data;

void setup() {
  for (int i = 0; i < numLEDs; i++) {
    pinMode(leds[i], OUTPUT);
  }
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    data = Serial.read();   // '0' to '5'
    int count = data - '0';

    // Turn OFF all first
    for (int i = 0; i < numLEDs; i++) {
      digitalWrite(leds[i], LOW);
    }

    // Turn ON based on finger count
    for (int i = 0; i < count; i++) {
      digitalWrite(leds[i], HIGH);
    }
  }
}