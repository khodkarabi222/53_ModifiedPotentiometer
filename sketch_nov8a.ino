#include <Servo.h>
#include <LiquidCrystal.h>

// --- LCD Shield ---
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

// --- سروو ---
Servo myservo;
int angle = 0;
int step = 1;
bool isRunning = true;

// --- ولوم ---
const int potPin = A1;
int speedDelay = 100; // مقدار اولیه

// --- تایمرها ---
unsigned long previousMillis = 0;       // کنترل حرکت سروو
unsigned long lastButtonCheck = 0;      // کنترل debounce دکمه
const unsigned long debounceDelay = 250; // 250ms برای حذف نویز دکمه

// --- تابع خواندن دکمه LCD Shield ---
int readButton() {
  int x = analogRead(A0);
  if (x < 50) return 1;       // Right
  else if (x < 195) return 2; // Up
  else if (x < 380) return 3; // Down
  else if (x < 555) return 4; // Left
  else if (x < 790) return 5; // Select
  else return 0;              
}

void setup() {
  myservo.attach(3);
  lcd.begin(16, 2);
  lcd.print("Servo + LCD + Pot");
  delay(1500);
  lcd.clear();
}

void loop() {
  unsigned long currentMillis = millis();

  // --- خواندن ولوم برای تنظیم سرعت ---
  int potValue = analogRead(potPin);
  speedDelay = map(potValue, 0, 1023, 20, 200); // سرعت بین 20 تا 200ms

  // --- بررسی دکمه‌ها (با debounce غیرمسدود) ---
  if (currentMillis - lastButtonCheck > debounceDelay) {
    int button = readButton();

    if (button == 5) { // SELECT → توقف / ادامه
      isRunning = !isRunning;
      lastButtonCheck = currentMillis;
    } 
    else if (button == 4) { // LEFT → تغییر جهت
      step = -step;
      lastButtonCheck = currentMillis;
    }
  }

  // --- کنترل حرکت سروو بدون delay ---
  if (isRunning && (currentMillis - previousMillis >= (unsigned long)speedDelay)) {
    previousMillis = currentMillis;

    angle += step;
    angle = constrain(angle, 0, 180); // جلوگیری از خروج از محدوده
    myservo.write(angle);

    if (angle >= 180 || angle <= 0) {
      step = -step; // تغییر جهت خودکار
    }
  }

  // --- نمایش روی LCD ---
  lcd.setCursor(0, 0);
  lcd.print("Angle: ");
  lcd.print(angle);
  lcd.print("   "); // پاک کردن اعداد قبلی

  lcd.setCursor(0, 1);
  lcd.print("Spd:");
  lcd.print(speedDelay);
  lcd.print("ms ");
  lcd.print(isRunning ? "ON " : "OFF");
}
