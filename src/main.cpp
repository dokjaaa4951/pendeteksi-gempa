#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo pintu;

const int sensorPin = 2;   // tombol (simulasi) / OUT sensor SW-420
const int ledHijau  = 3;
const int ledMerah  = 4;
const int buzzer    = 5;
const int servoPin  = 9;

bool gempa = false;
unsigned long terakhir = 0;

void tampil() {
  lcd.clear();
  digitalWrite(ledMerah, gempa);
  digitalWrite(ledHijau, !gempa);
  if (gempa) {
    tone(buzzer, 2000);
    lcd.print("GEMPA TERDETEKSI");
    pintu.write(90);              // pintu terbuka
    Serial.println("GEMPA TERDETEKSI");
  } else {
    noTone(buzzer);
    lcd.print("Aman");
    pintu.write(0);               // pintu tertutup
    Serial.println("Aman");
  }
}

void setup() {
  pinMode(sensorPin, INPUT);
  pinMode(ledHijau, OUTPUT);
  pinMode(ledMerah, OUTPUT);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pintu.attach(servoPin);
  tampil();
}

void loop() {
  bool getar = digitalRead(sensorPin) == HIGH;
  if (getar) terakhir = millis();

  // alarm tetap aktif sampai 2 detik tanpa getaran
  bool aktif = getar || (gempa && millis() - terakhir < 2000);
  if (aktif != gempa) {
    gempa = aktif;
    tampil();
  }
}
