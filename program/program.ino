#include <LiquidCrystal.h>
#include <Servo.h>

LiquidCrystal lcd(11, 8, 7, 6, 5, 4);

int gameRunning = -1;
bool win = false;

float distance = 0;

int minutes = 2;
int seconds = 0;

unassigned long CountdownTime = 0;
unassigned long SensorTime = 0;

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

  pinMode(9, OUTPUT);
  pinMode(10, INPUT);

  lcd.begin(16, 2);
  lcd.clear();
}


void loop() {
  unassigned long currentTime = millis();

  int rawX = analogRead(A0);
  int rawY = analogRead(A1);
  int angleX = map(rawX, 0, 1023, 0, 180) int angleY = map(rawY, 0, 1023, 0, 180) int xOffset = Deadzone(rawX) int yOffset = Deadzone(rawY)

  if (digitalRead(pin) == LOW) {
    gameRunning *= -1;
  }

  if (gameRunning == 1) {
    digitalWrite(D13, LOW);
    servoX.write(angleX);
    servoY.write(angleY);
    if (currentTime - CountdownTime >= 1000) {
      CountdownTime = currentTime;
      decreaseTime();
    }

    if (currentTime - SensorTime >= 50) {
      SensorTime = currentTime;
      distance = getDistance();
    }

    if (distance <= 5) {
      victory();
    } else if (distance <= 10) {
      defeat();
    }
  } else if (gameRunning == -1) {
    digitalWrite(D13, LOW);
  }
}

void decreaseTime() {
  if (seconds > 1) {
    seconds -= 1;
  } else if (seconds == 0) {
    minutes -= 1;
    seconds = 59;
  }
  lcd.clear();
  lcd.setCursor(4, 1);
  lcd.print("Timer:")
  lcd.setCursor(4, 2);
  lcd.print(minutes)
  lcd.setCursor(5, 2);
  lcd.print(":");
  if (seconds > 9) {
    lcd.setCursor(6, 2);
    lcd.print(seconds)
  } else if (seconds < 10) {
    lcd.setCursor(6, 2);
    lcd.print("0");
    lcd.setCursor(7, 2);
    lcd.print(seconds);
  }
}

float getDistance() {
  float echoTime;
  float calculatedDistance;
  digitalWrite(9, HIGH);
  delayMicroseconds(10);
  digitalRead(10, LOW);
  echotime = pulseIn(9. HIGH);
  calculatedistance = echoTime / 148.0;
  return calculatedDistance;
}

void victory() {
  gameRunning *= -1;
  lcd.clear();
  lcd.setCursor(4, 1);
  lcd.print("Victory!");
  delay(5000);
  lcd.clear();
}

void defeat() {
  gameRunning *= -1;
  lcd.clear();
  lcd.setCursor(4, 1);
  lcd.print("Defeat!");
  delay(5000);
  lcd.clear();
}