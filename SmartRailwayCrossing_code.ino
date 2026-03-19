#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>


LiquidCrystal_I2C lcd(0x27, 16, 2);
int mesure_distance_cm(byte trig_pin,byte dist_pin)
{
  digitalWrite(trig_pin,HIGH);
  delayMicroseconds(1000);
  digitalWrite(trig_pin,LOW);
  int value = (pulseIn(dist_pin,HIGH)/2)/29.1+2;
  if (value>255) { value=255; }
  delay(20);
  return value;
}
Servo servo_9;


int Distance;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.noCursor();
  lcd.noBlink();

  pinMode(11,OUTPUT);
  pinMode(12,INPUT);
  servo_9.attach(9);

  pinMode(3, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(2, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
}

void loop() {
  pinMode(11, OUTPUT);
  pinMode(12, INPUT);
  Distance = mesure_distance_cm(11,12);
  if (Distance < 15 && Distance > 0) {
    servo_9.write(0);
    lcd.setCursor(0,0);
    lcd.print("DANGER!");
    analogWrite(3,255);
    analogWrite(10,0);
    analogWrite(2,0);
    digitalWrite(4, HIGH);
    digitalWrite(5, LOW);
    digitalWrite(6, HIGH);
    tone(6,440);
    delay(200);
    digitalWrite(4, LOW);
    digitalWrite(5, HIGH);
    digitalWrite(6, LOW);
    noTone(6);
    delay(200);

  } else {
    delay(3000);
    servo_9.write(90);
    digitalWrite(4, LOW);
    digitalWrite(5, LOW);
    digitalWrite(6, LOW);
    noTone(6);
    lcd.setCursor(0,0);
    lcd.print("Safe   ");
    analogWrite(3,0);
    analogWrite(10,255);
    analogWrite(2,0);
    delay(100);

  }

}