// Automatic Street Light using LDR Sensor on Arduino Uno

const int ldrPin = A2;          // Analog pin connected to the LDR module output (AO)
const int streetLightPin = 12;  // Digital pin connected to the street light LED (through a 220 ohm resistor)

// Calibrate this threshold using the Serial Monitor.
// LDR module in the Wokwi simulation: dark = HIGH reading (~1014), bright = LOW reading (~10).
// If your real module behaves the other way round, change > to < in the if condition.
int lightThreshold = 420;

void setup() {
  pinMode(streetLightPin, OUTPUT);
  digitalWrite(streetLightPin, LOW);  // Start with street light OFF
  Serial.begin(9600);
}

void loop() {
  int sensorValue = analogRead(ldrPin);  // Reads 0 to 1023

  // Print current light level to Serial Monitor for calibration
  Serial.print("LDR Reading: ");
  Serial.print(sensorValue);

  if (sensorValue > lightThreshold) {
    digitalWrite(streetLightPin, HIGH);  // Dark: turn street light ON
    Serial.println(" -> Dark: Street light ON");
  } else {
    digitalWrite(streetLightPin, LOW);   // Bright: turn street light OFF
    Serial.println(" -> Bright: Street light OFF");
  }

  delay(200);  // Short delay for stability
}
