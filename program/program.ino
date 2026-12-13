#include <LiquidCrystal.h>
#include <Servo.h>

LiquidCrystal lcd(11, 8, 7, 6, 5, 4);

int gameRunning = -1;
bool win = false;

float distance = 0;

int minutes = 2;
int seconds = 0;

unsigned long CountdownTime = 0;
unsigned long SensorTime = 0;

Servo servoX;
Servo servoY;

bool PreviousButtonState = HIGH;

const int DEADZONE = 40;

int Deadzone(int raw, int center = 512, int deadzone = DEADZONE) {
  int delta = raw - center;
  if (abs(delta) < deadzone) {
    return 0;
  }
  return delta;
}


void setup() {
  pinMode(13, OUTPUT);
  pinMode(12, INPUT_PULLUP);
  pinMode(2, INPUT_PULLUP);

  servoX.attach(16);
  servoY.attach(17);

  digitalWrite(13, LOW);

  pinMode(9, OUTPUT);
  pinMode(10, INPUT);

  lcd.begin(16, 2);
  lcd.clear();

}


void loop() {
  unsigned long currentTime = millis();

  int rawX = analogRead(A0);
  int rawY = analogRead(A1);
  int angleX = map(rawX, 0, 1023, 0, 180) ;
  int angleY = map(rawY, 0, 1023, 0, 180) ;
  int xOffset = Deadzone(rawX);
  int yOffset = Deadzone(rawY);

  bool currentButtonState = digitalRead(12); 
  if (PreviousButtonState == LOW && currentButtonState == HIGH) { 
    gameRunning *= -1;
    delay(50); 
  }
  PreviousButtonState = currentButtonState; 

  if (gameRunning == 1) {
    digitalWrite(13, HIGH);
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

    if ( distance > 0 && distance <= 5) {
      victory();
    } else if (distance > 0 && distance <= 10) {
      defeat();
    } 

  } else if (gameRunning == -1) {
    digitalWrite(13, LOW);
    minutes = 2;
    seconds = 0;
  }
}

void decreaseTime() {
  if (seconds == 0 && minutes == 0){
    defeat();
    return;
  } else if (seconds > 0) {
    seconds -= 1;
  } else if (seconds == 0) {
    minutes -= 1;
    seconds = 59;
  }
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("Countdown:");
  lcd.setCursor(6, 1);
  lcd.print(minutes);
  lcd.setCursor(7, 1);
  lcd.print(":");
  if (seconds > 9) {
    lcd.setCursor(8, 1);
    lcd.print(seconds);
  } else if (seconds < 10) {
    lcd.setCursor(8, 1);
    lcd.print("0");
    lcd.setCursor(9, 1);
    lcd.print(seconds);
  }
}

float getDistance() {
  float echoTime;
  float calculatedDistance;
  digitalWrite(9, HIGH);
  delayMicroseconds(10);
  digitalWrite(9, LOW); 
  echoTime = pulseIn(10, HIGH); 
  calculatedDistance = echoTime / 148.0; 
  return calculatedDistance;
}

void victory() {
  gameRunning *= -1;
  distance = 0;
  lcd.clear();
  lcd.setCursor(4, 0);
  lcd.print("Victory!");
  delay(5000);
  lcd.clear();
  PreviousButtonState = digitalRead(12);
}

void defeat() {
  gameRunning *= -1;
  distance = 0;
  lcd.clear();
  lcd.setCursor(4, 0);
  lcd.print("Defeat!");
  delay(5000);
  lcd.clear();
  PreviousButtonState = digitalRead(12);
}