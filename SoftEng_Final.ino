// ---------------- Libraries ----------------
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// ---------------- LCD -----------------------
LiquidCrystal_I2C lcd(0x27,16,2);

// ---------------- Servo ---------------------
Servo gateServo;

// ---------------- Ultrasonic Pins -----------
const int trig1 = 12;   
const int echo1 = 13;

const int trig2 = 9;    
const int echo2 = 8;

const int trig3 = 11;   
const int echo3 = 10;

// ---------------- LED -----------------------
int LED1 = 2;

// ---------------- Variables -----------------
int Slot = 4; 
int flagEntry = 0;
int flagExit = 0;

int enterCount = 0;  
int exitCount = 0;   

bool lastOccupied = false;

// ---------------- Function ------------------
long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  return duration * 0.0343 / 2;
}

// ---------------- Setup ---------------------
void setup() {

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(trig1, OUTPUT);  
  pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT);  
  pinMode(echo2, INPUT);
  pinMode(trig3, OUTPUT);  
  pinMode(echo3, INPUT);

  pinMode(LED1, OUTPUT);

  gateServo.attach(4);
  gateServo.write(100);
}

// ---------------- LOOP -----------------------
void loop() {

  long dist1 = getDistance(trig1, echo1);
  long dist2 = getDistance(trig2, echo2);
  long dist3 = getDistance(trig3, echo3);

  bool isOccupied = (dist1 < 10);
  digitalWrite(LED1, isOccupied ? HIGH : LOW);

  // ---------------- CAR PARKED ------------------
  if (isOccupied && !lastOccupied) {
    if (Slot > 0) Slot--;

    Serial.println("CAR_PARKED");
    Serial.print("ENTER_COUNT: "); Serial.println(enterCount);
    Serial.print("EXIT_COUNT: ");  Serial.println(exitCount);
    Serial.print("SLOTS: ");       Serial.println(Slot);
    Serial.println();

    lcd.clear();
    lcd.setCursor(0,0); lcd.print("  Car Parked");
    lcd.setCursor(0,1); lcd.print("Slots Left: "); lcd.print(Slot);
    delay(2000);
  }

  // ---------------- CAR LEFT --------------------
  if (!isOccupied && lastOccupied) {
    if (Slot < 4) Slot++;

    Serial.println("CAR_LEFT");
    Serial.print("ENTER_COUNT: "); Serial.println(enterCount);
    Serial.print("EXIT_COUNT: ");  Serial.println(exitCount);
    Serial.print("SLOTS: ");       Serial.println(Slot);
    Serial.println();

    lcd.clear();
    lcd.setCursor(0,0); lcd.print("  Car Left");
    lcd.setCursor(0,1); lcd.print("Slots Left: "); lcd.print(Slot);
    delay(2000);
  }

  lastOccupied = isOccupied;

  // ---------------- ENTRY GATE --------------------
  if (dist2 < 10 && flagEntry == 0) {

    flagEntry = 1;
    gateServo.write(0);

    enterCount++;

    Serial.println("CAR_ENTER");
    Serial.print("ENTER_COUNT: "); Serial.println(enterCount);
    Serial.print("EXIT_COUNT: ");  Serial.println(exitCount);
    Serial.print("SLOTS: ");       Serial.println(Slot);
    Serial.println();

    lcd.clear();
    lcd.setCursor(0,0); lcd.print("   Car Entering");
    lcd.setCursor(0,1); lcd.print("Slots Left: "); lcd.print(Slot);
    delay(2000);
  }

  // ---------------- EXIT GATE ---------------------
  if (dist3 < 10 && flagExit == 0) {

    flagExit = 1;
    gateServo.write(0);

    exitCount++;

    Serial.println("CAR_EXIT");
    Serial.print("ENTER_COUNT: "); Serial.println(enterCount);
    Serial.print("EXIT_COUNT: ");  Serial.println(exitCount);
    Serial.print("SLOTS: ");       Serial.println(Slot);
    Serial.println();

    lcd.clear();
    lcd.setCursor(0,0); lcd.print("    Car Exit");
    lcd.setCursor(0,1); lcd.print("Slots Left: "); lcd.print(Slot);
    delay(2000);
  }

  // ---------------- CLOSE GATE ---------------------
  if (flagEntry == 1 || flagExit == 1) {
    gateServo.write(100);
    flagEntry = 0;
    flagExit = 0;
  }

  // ---------------- HOME LCD -----------------------
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("    WELCOME!     ");
  lcd.setCursor(0,1);
  lcd.print("Slots Left: ");
  lcd.print(Slot);

  delay(300);
}

