
const int LDR_PIN = A0;
const int LED_PIN = 9;

int threshold = 500;
int lightValue = 0;

unsigned long previousSensorTime = 0;
unsigned long previousPrintTime = 0;

const unsigned long sensorInterval = 100;
const unsigned long printInterval = 1000;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  unsigned long currentTime = millis();

  // Read sensor every 100 ms
  if (currentTime - previousSensorTime >= sensorInterval) {
    previousSensorTime = currentTime;

    lightValue = analogRead(LDR_PIN);

    if (lightValue < threshold) {
      digitalWrite(LED_PIN, HIGH);
    } else {
      digitalWrite(LED_PIN, LOW);
    }
  }

  // Print readings every 1000 ms
  if (currentTime - previousPrintTime >= printInterval) {
    previousPrintTime = currentTime;

    Serial.print("Light Value: ");
    Serial.println(lightValue);
  }
}
