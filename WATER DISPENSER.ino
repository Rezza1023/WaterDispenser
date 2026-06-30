#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define trigger 5
#define echo 4
#define Relay 6

float time = 0, distance = 0;

LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long previousMillis = 0;
const long interval = 5000;

bool displaySurnames = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(Relay, OUTPUT);
  
  lcd.begin(16, 2);
  lcd.backlight();
  
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("Automatic");
  lcd.setCursor(0, 1);
  lcd.print("Water Dispenser");
  
  previousMillis = millis();
  
  delay(2000);
}

void loop() {
  measure_distance();
  
  if (distance < 5) {
    digitalWrite(Relay, HIGH);
  } else {
    digitalWrite(Relay, LOW);
  }
  
  unsigned long currentMillis = millis();
  
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    
    if (displaySurnames) {
      lcd.clear();
      lcd.setCursor(3, 0);
      lcd.print("Automatic");
      lcd.setCursor(0, 1);
      lcd.print("Water Dispenser");
    } else {
      lcd.clear();
      lcd.setCursor(5, 0);
      lcd.print("Silla");
      lcd.setCursor(0, 1);
      lcd.print("Santiago&Gaite");
    }
    
    displaySurnames = !displaySurnames;
  }
  
  delay(500);
}

void measure_distance() {
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  time = pulseIn(echo, HIGH);
  
  distance = time * 200 / 20000;
  Serial.print("Distance: ");
  Serial.println(distance);
}
