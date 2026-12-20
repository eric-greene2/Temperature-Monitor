
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize LCD (16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin assignments
const int tempPin = A0;
const int buzzerPin = 5;
const int ledPin = 3;

// Temperature thresholds (Fahrenheit)
const float lowerThreshold = 75.0; //Lower boundary temperature
const float upperThreshold = 85.0; //Upper boundary temperature

void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  lcd.init(); //Initialize LCD
  lcd.backlight();

  Serial.begin(9600); //Start communication between Arduino and LCD
}

void loop() {

  // Read TMP36 sensor
  int sensorValue = analogRead(tempPin); //Read the voltage being outputted by the TMP36

  // Convert analog reading to voltage
  float voltage = sensorValue * (5.0 / 1023.0); //ADC 

  // Calculate temperatures
  float temperatureC = (voltage - 0.5) * 100.0; //0.5 gives the offset
  float temperatureF = (temperatureC * 9.0 / 5.0) + 32.0;

  // Display temperatures in Serial Monitor
  Serial.print(temperatureF);
  Serial.print(" F / ");
  Serial.print(temperatureC);
  Serial.println(" C");

  // Display Fahrenheit on left and Celsius on right
  lcd.setCursor(0, 0);
  lcd.print(temperatureF, 1);
  lcd.print(" F");

  lcd.setCursor(9, 0);
  lcd.print(temperatureC, 1);
  lcd.print(" C ");

  // Clear second LCD row
  lcd.setCursor(0, 1);
  lcd.print("                ");

  // Check temperature thresholds
  if (temperatureF < lowerThreshold) {

    // Cold warning
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000);

    lcd.setCursor(0, 1);
    lcd.print("Cold Warning!");

  }
  else if (temperatureF > upperThreshold) {

    // Heat warning
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000);

    lcd.setCursor(0, 1);
    lcd.print("Heat Warning!");

  }
  else {

    // Normal temperature range
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);

    lcd.setCursor(0, 1);
    lcd.print("Temp Normal");

  }

  delay(500);
}
