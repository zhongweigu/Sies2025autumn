#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <LiquidCrystal.h>

Adafruit_MPU6050 mpu;

// 用并口驱动 LCD：参数依次是 RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 10, 9, 8, 7);

int buzzerPin = 6; // 蜂鸣器接 D6（你也可以改别的）

#define REST_THRESHOLD 1.2
#define G_VALUE 9.81

void setup() {
  Serial.begin(115200);

  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) delay(10);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  delay(100);

  lcd.begin(16, 2);  // 初始化 16x2 LCD
  lcd.setCursor(0, 0);
  lcd.print("Fall Detection");
  lcd.setCursor(0, 1);
  lcd.print("Ready...");

  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float ax = a.acceleration.x / G_VALUE;
  float ay = a.acceleration.y / G_VALUE;
  float az = a.acceleration.z / G_VALUE;
  float accMagnitude = sqrt(ax * ax + ay * ay + az * az);

  Serial.print("Acc magnitude: ");
  Serial.println(accMagnitude);

  // LCD 第一行实时显示加速度
  lcd.setCursor(0, 0);
  lcd.print("Acc:");
  lcd.print(accMagnitude, 2);
  lcd.print("g   ");  // 用空格覆盖旧字符

  // 判断是否跌倒
  if (accMagnitude > REST_THRESHOLD) {
    Serial.println("Fall confirmed!");
    lcd.setCursor(0, 1);
    lcd.print("Fall detected!  ");
    tone(buzzerPin, 1000);
    delay(2000);
    noTone(buzzerPin);
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Monitoring...   ");
  }

  delay(200);
}
