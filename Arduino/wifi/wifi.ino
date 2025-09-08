#define BLYNK_TEMPLATE_ID "TMPL6E7HCAT-0"
#define BLYNK_TEMPLATE_NAME "NHA THONG MINH"
#define BLYNK_DEVICE_NAME "MySmartHome"
#define BLYNK_FIRMWARE_VERSION "0.1.0"
#define BLYNK_PRINT Serial
#define APP_DEBUG
#define USE_NODE_MCU_BOARD


#include <BlynkEdgent.h>

#define LED_PIN D8            //4
#define LIGHT_SENSOR_PIN D7   //7
#define MOTION_SENSOR_PIN D5  //9
#define BLINK_PIN D4          //10
#define MANUAL_PIN D3         //12
#define AUTO_PIN D1           //13


BlynkTimer timer;
WidgetLED LEDCONNECT(V0);  // LED Widget
#define LIGHT_SENSOR V1
#define MOTION_SENSOR V2
#define AUTO_MODE V3
#define MANUAL_MODE V4
#define WARNING_MODE V5

bool ledValue = false;
bool lightValue = false;
bool motionDetected = false;
bool blinkValue = false;
bool isAutoMode = false;
bool isManualMode = false;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(MOTION_SENSOR_PIN, INPUT);
  pinMode(LIGHT_SENSOR_PIN, INPUT);
  pinMode(BLINK_PIN, OUTPUT);
  pinMode(MANUAL_PIN, INPUT_PULLUP);
  pinMode(AUTO_PIN, INPUT_PULLUP);


  Serial.begin(115200);
  delay(100);
  BlynkEdgent.begin();

  timer.setInterval(1000L, updateSensors);
  //timer.setInterval(1000L, controlLED);
}

void loop() {
  BlynkEdgent.run();
  timer.run();
}

// Cập nhật giá trị cảm biến ánh sáng và chuyển động
void updateSensors() {
  bool currentLedValue = digitalRead(LED_PIN);
  bool currentLightValue = !((bool)digitalRead(LIGHT_SENSOR_PIN));
  bool currentMotionDetected = digitalRead(MOTION_SENSOR_PIN);
  bool currentBlinkValue = digitalRead(BLINK_PIN);
  bool currentManualMode = !((bool)digitalRead(MANUAL_PIN));
  bool currentAutoMode = digitalRead(AUTO_PIN);

  // Cập nhật và gửi dữ liệu nếu có sự thay đổi
  if (currentLedValue != ledValue) {
    ledValue = currentLedValue;
    if (ledValue) {
      LEDCONNECT.on();
    } else {
      LEDCONNECT.off();
    }
  }


  if (currentLightValue != lightValue) {
    if (isAutoMode) {
      lightValue = currentLightValue;
      Blynk.virtualWrite(LIGHT_SENSOR, lightValue);
    } else {
      Blynk.virtualWrite(LIGHT_SENSOR, 0);
    }
  }

  if (currentMotionDetected != motionDetected) {
    if (isAutoMode) {
      motionDetected = currentMotionDetected;
      Blynk.virtualWrite(MOTION_SENSOR, motionDetected);
    } else {
      Blynk.virtualWrite(MOTION_SENSOR, 0);
    }
  }

  if (currentBlinkValue != blinkValue) {
    if (isAutoMode) {
      blinkValue = currentBlinkValue;
      Blynk.virtualWrite(WARNING_MODE, blinkValue);
    } else {
      Blynk.virtualWrite(WARNING_MODE, 0);
    }
  }

  if (currentManualMode != isManualMode) {
    isManualMode = currentManualMode;
    Blynk.virtualWrite(MANUAL_MODE, isManualMode);
  }

  if (currentAutoMode != isAutoMode) {
    isAutoMode = currentAutoMode;
    Blynk.virtualWrite(AUTO_MODE, isAutoMode);
  }

  // Cập nhật trạng thái LED widget
  // if (ledValue) {
  //   LEDCONNECT.on();
  // } else {
  //   LEDCONNECT.off();
  // }
}


// Kiểm soát LED dựa trên chế độ
// void controlLED() {
//   if (isAutoMode) {
//     if (lightValue == LOW && motionDetected == HIGH) {  // Tắt đèn khi có ánh sáng, bật đèn khi có người
//       //digitalWrite(LED_PIN, HIGH);
//       LEDCONNECT.on();
//     } else {
//       //digitalWrite(LED_PIN, LOW);
//       LEDCONNECT.off();
//     }
//   } else if (isManualMode) {
//     // Không xử lý trong chế độ thủ công, phụ thuộc vào nút bấm từ app

//   } else {
//     // Khi không ở chế độ Auto hoặc Manual, đảm bảo LED luôn tắt
//     //digitalWrite(LED_PIN, LOW);
//     //LEDCONNECT.off();
//   }
// }

// // Xử lý chế độ Auto
// BLYNK_WRITE(AUTO_MODE) {
//   isAutoMode = param.asInt();
//   if (isAutoMode) {
//     isManualMode = false;  // Tắt chế độ thủ công khi Auto bật
//     Blynk.virtualWrite(MANUAL_MODE, 0);
//   }
// }

// // Xử lý chế độ Thủ công
// BLYNK_WRITE(MANUAL_MODE) {
//   isManualMode = param.asInt();
//   if (isManualMode) {
//     isAutoMode = false;  // Tắt chế độ Auto khi thủ công bật
//     Blynk.virtualWrite(AUTO_MODE, 0);
//   }
// }

// // Điều khiển LED thủ công
// BLYNK_WRITE(V0) {
//   if (isManualMode) {
//     bool ledState = param.asInt();
//     if (ledState) {
//       //LEDCONNECT.on();
//     } else {
//       //LEDCONNECT.off();
//     }
//   }
// }
// // Xử lý chế độ ánh sáng
// BLYNK_WRITE(LIGHT_SENSOR) {
//   if (isAutoMode) {
//     bool lightState = param.asInt();
//     Blynk.virtualWrite(LIGHT_SENSOR, lightState);
//   } else {
//     Blynk.virtualWrite(LIGHT_SENSOR, 0);
//   }
// }
// // Xử lý chế độ chuyển động
// BLYNK_WRITE(MOTION_SENSOR) {
//   if (isAutoMode) {
//     bool motionState = param.asInt();
//     Blynk.virtualWrite(MOTION_SENSOR, motionState);
//   } else {
//     Blynk.virtualWrite(MOTION_SENSOR, 0);
//   }
// }