#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo door;

int parentBtn = 2;
int childBtn = 3;
int reportBtn = 4;
int greenLED = 6;
int redLED = 7;
int buzzer = 8;

void setup() {
  pinMode(parentBtn, INPUT_PULLUP);
  pinMode(childBtn, INPUT_PULLUP);
  pinMode(reportBtn, INPUT_PULLUP);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);
  door.attach(9);
  door.write(90); // door open
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
}

void loop() {
  bool parent = digitalRead(parentBtn) == LOW;
  bool child = digitalRead(childBtn) == LOW;
  bool report = digitalRead(reportBtn) == LOW;

  if (report) {
    digitalWrite(greenLED, LOW);
    door.write(90);
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("REPORT SENT");
    lcd.setCursor(0,1); lcd.print("Coach2 Majestic");
    Serial.println("ALERT: Left behind reported, Coach 2, Majestic, Time logged");
    digitalWrite(redLED, HIGH);
    tone(buzzer, 1000, 300);
    delay(2000);
  }
  else if (child && !parent) {
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("ALERT! CHILD");
    lcd.setCursor(0,1); lcd.print("LEFT BEHIND!");
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
    tone(buzzer, 1200);
    door.write(90); // hold door open
  }
    else if (parent && !child) {
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("PARENT ALERT");
    lcd.setCursor(0,1); lcd.print("Searching child");
    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);
    noTone(buzzer);
    door.write(90);   // hold door open
  }
  else {
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("MetroGuard");
    lcd.setCursor(0,1); lcd.print(parent && child ? "Parent+Child OK" : "Normal");
    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);
    noTone(buzzer);
    door.write(0); // door closed
  }
  delay(300);
}
