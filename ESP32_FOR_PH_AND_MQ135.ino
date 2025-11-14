#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Địa chỉ I2C thường gặp của LCD là 0x27 hoặc 0x3F
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Chân kết nối
const int MQ135_PIN   = 34;   // AOUT MQ135
const int PH_PIN      = 35;   // AO module pH
const int BUZZER_PIN  = 25;   // Còi

// Thông số ADC của ESP32 (mặc định 12-bit: 0-4095)
const float ADC_MAX   = 4095.0;
const float VREF      = 3.3;  // Điện áp tham chiếu

void setup() {
  Serial.begin(115200);

  // Khởi tạo LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  HE THONG DO GAS ");
  lcd.setCursor(0, 1);
  lcd.print("   VA DO pH NUOC  ");
  delay(2000);
  lcd.clear();

  // Cấu hình chân còi
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Cấu hình chân analog (không bắt buộc nhưng rõ ràng)
  pinMode(MQ135_PIN, INPUT);
  pinMode(PH_PIN, INPUT);
}

void loop() {
  // Đọc giá trị ADC
  int gasRaw = analogRead(MQ135_PIN);
  int phRaw  = analogRead(PH_PIN);

  // Chuyển sang điện áp
  float gasVolt = (gasRaw / ADC_MAX) * VREF;
  float phVolt  = (phRaw  / ADC_MAX) * VREF;

  // TÍNH pH (GẦN ĐÚNG) – CẦN CALIB CHUẨN LẠI
  // Đây chỉ là ví dụ đơn giản, bạn phải dùng dung dịch pH 4 / 7 / 10 để hiệu chỉnh:
  // pH = slope * voltage + offset
  // Tạm dùng công thức demo:
  float phValue = 3.5 * phVolt;   // Ví dụ: 3.5 là hệ số gần đúng

  // In ra Serial để debug
  Serial.print("MQ135 raw: "); Serial.print(gasRaw);
  Serial.print("  ("); Serial.print(gasVolt, 2); Serial.print("V)");
  Serial.print(" | pH raw: "); Serial.print(phRaw);
  Serial.print("  Volt: "); Serial.print(phVolt, 2);
  Serial.print("  pH: "); Serial.println(phValue, 2);

  // HIEN THI LCD
  lcd.setCursor(0, 0);
  lcd.print("MQ135: ");
  lcd.print(gasRaw);
  lcd.print("     ");  // xoá số dư

  lcd.setCursor(0, 1);
  lcd.print("Gas V: ");
  lcd.print(gasVolt, 2);
  lcd.print("V   ");

  lcd.setCursor(0, 2);
  lcd.print("pH raw: ");
  lcd.print(phRaw);
  lcd.print("    ");

  lcd.setCursor(0, 3);
  lcd.print("pH: ");
  lcd.print(phValue, 2);
  lcd.print("       ");

  // ĐIỀU KIỆN BÁO ĐỘNG
  bool gasBad = gasRaw > 2000;              // Ngưỡng khí (tuỳ bạn chỉnh)
  bool phBad  = (phValue < 6.5 || phValue > 8.5); // Ví dụ nước an toàn 6.5–8.5

  if (gasBad || phBad) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(500);  // Đọc lại sau 0.5s
}
