#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 20, 4);
#include "RTClib.h"
RTC_DS3231 rtc;
char daysOfTheWeek[7][12] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };


int switchMode = 13;
int switchLedCraft = 12;
int blink = 10;
int pir = 9;
int ldr = 7;
int led = 4;

int ldrState;
bool ledState = false;
bool buttonMode = false;  //Chế độ tự động (bật/tắt bằng nút)

void setup() {
  Serial.begin(9600);
  pinMode(led, OUTPUT);
  pinMode(pir, INPUT);
  pinMode(ldr, INPUT_PULLUP);
  pinMode(blink, OUTPUT);
  pinMode(switchLedCraft, INPUT_PULLUP);
  pinMode(switchMode, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  lcd.begin(20, 4);

  

    // initializing the rtc
    if(!rtc.begin()) {
        Serial.println("Couldn't find RTC!");
        Serial.flush();
        while (1) delay(10);
    }
    rtc.adjust(DateTime(2024, 12, 24, 20, 49, 0));
    if(rtc.lostPower()) {
        // this will adjust to the date and time at compilation
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }

    //we don't need the 32K Pin, so disable it
    rtc.disable32K();

  setText("TEAM 6", 0);
  setText("Xin Chao!", 1);
  delay(1000);
  setText("Chu de 5", 0);
  setText("Thiet ke he thong", 1);
  setText("dieu khien den thong", 2);
  setText("minh", 3);
  delay(1000);
  lcd.clear();
  setText("Thanh vien", 0);
  delay(1000);
  setText("Dam Dinh Hung", 0);
  setText("Nguyen Phung N.Luong", 1);
  setText("Tran Thu Ngoc Phung", 2);
  setText("Pham Tien Thanh", 3);
  delay(1000);
  lcd.clear();
  setText("Chu de 5", 0);
  setText("H.T Den Thong Minh ", 1);
}

void loop() {

  buttonMode = digitalRead(switchMode);
  if (!buttonMode) {
    digitalWrite(blink, LOW);
    if (digitalRead(switchLedCraft) == 0) {
      Serial.println("Đang bật đèn thủ công!");
      lcd.setCursor(0, 3);
      lcd.print("LED: ON                     ");
      digitalWrite(led, HIGH);
    } else {
      Serial.println("Đang tắt đèn thủ công!");
      lcd.setCursor(0, 3);
      lcd.print("LED: OFF                   ");
      digitalWrite(led, LOW);
    }
    

  } else {
    if ((getHour(rtc.now()) >= 0) && (getHour(rtc.now()) < 6)) {
      if (digitalRead(pir) == HIGH) {
        // Có chuyển động
        Serial.println("Phát hiện chuyển động!");

        // Bật đèn
        //digitalWrite(led, HIGH);

        // Bật speaker
        digitalWrite(blink, HIGH);
        // Kích hoạt camera
        // digitalWrite(cameraPin, HIGH);
        // delay(5000);  // Ghi hình trong 5 giây
        // digitalWrite(cameraPin, LOW);

        // delay(2000);  // Chờ để tránh kích hoạt liên tục
      } else {
        digitalWrite(blink, LOW);
      }
    } else {
      digitalWrite(blink, LOW);
    }



    // LDR - Kiểm tra cảm biến ánh sáng
    ldrState = digitalRead(ldr);

    if (ldrState == LOW) {
      digitalWrite(led, LOW);  // Tắt đèn khi có ánh sáng
      lcd.setCursor(0, 3);
      lcd.print("LED: OFF                   ");
      Serial.println("Phát hiện có ánh sáng!");
      delay(1000);
      setText(getDate(rtc.now()), 2);
      setText(getTime(rtc.now()), 3);
      // Sau đó 1s sẽ hiển thị chủ đề và cuộn chữ
      delay(1000);
    } else {
      if (digitalRead(pir) == HIGH) {
        Serial.println("Phát hiện có người!");
        lcd.setCursor(0, 3);
        lcd.print("LED: ON                ");
        digitalWrite(led, HIGH);
      } else {
        Serial.println("Không có người!");
        lcd.setCursor(0, 3);
        lcd.print("LED: OFF                   ");
        digitalWrite(led, LOW);
      }
      delay(500);
    }
  }
}

void setText(String text, int line) {
  // Kiểm tra cảm biến PIR
  if (digitalRead(pir) == HIGH) return;

  // Tính toán độ dài chuỗi và căn giữa
  int length = text.length();
  if (length > 20) {
    text = text.substring(0, 20);  // Cắt chuỗi nếu vượt quá 20 ký tự
  } else {
    int padding = (20 - length) / 2;  // Số khoảng trắng cần thêm ở trước
    for (int i = 0; i < padding; i++) {
      text = " " + text;  // Thêm khoảng trắng vào đầu chuỗi
    }
    while (text.length() < 20) {
      text += " ";  // Thêm khoảng trắng vào cuối chuỗi nếu cần
    }
  }

  // Hiển thị chuỗi trên dòng mong muốn
  lcd.setCursor(0, line);
  lcd.print(text);
}

String getTime(DateTime now) {
  String timeStr = "";

  // Thêm giờ
  if (now.hour() <= 9) {
    timeStr += "0";
  }
  timeStr += String(now.hour()) + ":";

  // Thêm phút
  if (now.minute() <= 9) {
    timeStr += "0";
  }
  timeStr += String(now.minute()) + ":";

  // Thêm giây
  if (now.second() <= 9) {
    timeStr += "0";
  }
  timeStr += String(now.second());

  // In thời gian
  return timeStr;
}

int getHour(DateTime now) {
  return now.hour();
}

String getDate(DateTime now) {
  String dateStr = "";

  // Thêm thứ
  dateStr += String(daysOfTheWeek[now.dayOfTheWeek()]) + ",";

  // Thêm ngày
  if (now.day() <= 9) {
    dateStr += "0";
  }
  dateStr += String(now.day()) + "/";

  // Thêm tháng
  if (now.month() <= 9) {
    dateStr += "0";
  }
  dateStr += String(now.month()) + "/";

  // Thêm năm
  dateStr += String(now.year());

  // In ngày tháng
  return dateStr;
}