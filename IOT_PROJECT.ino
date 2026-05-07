#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial bt(10, 11);

// Ultrasonic pins
#define T1_TRIG A0
#define T1_ECHO A1
#define T2_TRIG A2
#define T2_ECHO A3
#define T3_TRIG 8
#define T3_ECHO 9	

// Relays
#define PUMP 3
#define V1 4
#define V2 5
#define V3 6

#define BUZZER 13
#define FLOW 2
volatile int flowCount = 0;
bool autoMode = true;
void flowISR() {
  flowCount++;
}

long readUltrasonic(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  return pulseIn(echo, HIGH) * 0.034 / 2;
}

void setup() {
  pinMode(T1_TRIG, OUTPUT); pinMode(T1_ECHO, INPUT);
  pinMode(T2_TRIG, OUTPUT); pinMode(T2_ECHO, INPUT);
  pinMode(T3_TRIG, OUTPUT); pinMode(T3_ECHO, INPUT);
  pinMode(PUMP, OUTPUT);
  pinMode(V1, OUTPUT);
  pinMode(V2, OUTPUT);
  pinMode(V3, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(FLOW, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(FLOW), flowISR, RISING);
  lcd.init();
  lcd.backlight();
  bt.begin(9600);
  digitalWrite(PUMP, HIGH);
  digitalWrite(V1, HIGH);
  digitalWrite(V2, HIGH);
  digitalWrite(V3, HIGH);
  lcd.print("Water Tank Sys");
  delay(2000);
  lcd.clear();
}

void loop() {
  long d1 = readUltrasonic(T1_TRIG, T1_ECHO);
  long d2 = readUltrasonic(T2_TRIG, T2_ECHO);
  long d3 = readUltrasonic(T3_TRIG, T3_ECHO);

  if (autoMode) {
    controlTank(d1, V1);
    controlTank(d2, V2);
    controlTank(d3, V3);
  }

  lcd.setCursor(0, 0);
  lcd.print("T1:");
  lcd.print(d1);
  lcd.print(" T2:");
  lcd.print(d2);

  lcd.setCursor(0, 1);
  lcd.print("T3:");
  lcd.print(d3);
  lcd.print(" F:");
  lcd.print(flowCount);
  bluetoothControl();
  delay(500);
}

void controlTank(long dist, int valve) {
  if (dist > 25) { // LOW
    digitalWrite(valve, LOW);
    digitalWrite(PUMP, LOW);
    bt.println("Water Low Alert");
    tone(BUZZER, 1000, 200);
  }
  if (dist < 8) { // FULL
    digitalWrite(valve, HIGH);
    digitalWrite(PUMP, HIGH);
  }
}

void bluetoothControl() {
  if (!bt.available()) return;
  String cmd = bt.readStringUntil('\n');

  if (cmd == "A1") autoMode = true;
  if (cmd == "A0") autoMode = false;

  if (!autoMode) {
    if (cmd == "P1") digitalWrite(PUMP, LOW);
    if (cmd == "P0") digitalWrite(PUMP, HIGH);
    if (cmd == "V11") digitalWrite(V1, LOW);
    if (cmd == "V10") digitalWrite(V1, HIGH);
    if (cmd == "V21") digitalWrite(V2, LOW);
    if (cmd == "V20") digitalWrite(V2, HIGH);
if (cmd == "V31") digitalWrite(V3, LOW);
if (cmd == "V30") digitalWrite(V3, HIGH);
}
} 


