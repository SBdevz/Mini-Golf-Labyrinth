#include <LiquidCrystal.h>
#include <Servo.h>

LiquidCrystal lcd(11, 8, 7, 6, 5, 4);

int gameRunning = -1;
bool win = false;

Servo servoX;
Servo servoY;

int Deadzone(int raw, int center = 512, int deadzone = DEADZONE) {
  int delta = raw - center;
  if (abs(delta) < deadzone) {
    retrun 0;
  }
  return delta;
}


void setup() {
  pinMode(13, OUTPUT);
  pinMode(12, INPUT_PULLUP);
  pinMode(2, INPUT_PULLUP);
  servoX.attach(16);
  servoY.attach(17);

  digitalWrite(D13, LOW);

  lcd.begin(16, 2);
  lcd.clear();
}


void loop() {
  int rawX = analogRead(A0);
  int rawY = analogRead(A1);
  int angleX = map(rawX, 0, 1023, 0, 180)
  int angleY = map(rawY, 0, 1023, 0, 180)
  int xOffset = Deadzone(rawX)
  int yOffset = Deadzone(rawY)

  if(digitalRead(pin) == LOW) {
    gameRunning *= -1;
  }

  if(gameRunning == 1)
    digitalWrite(D13, HIGH);
    lcd.setCursor(4,1);
    lcd.print("Timer")
    servoX.write(angleX);
    servoY.write(angleY);

  delay(100);
}

