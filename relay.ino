int ldrPin = A0;
int relayPin = 7;

int threshold = 600; // adjust based on your room

void setup() {
  pinMode(relayPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int ldrValue = analogRead(ldrPin);

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  if (ldrValue > threshold) {
    digitalWrite(relayPin, LOW);  // ON (relay is active LOW)
    Serial.println("Bulb ON");
  } else {
    digitalWrite(relayPin, HIGH); // OFF
    Serial.println("Bulb OFF");
  }

  delay(300);
}