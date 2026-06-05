#include <Arduino.h>

const int ledPins[] = {13, 12, 14, 27};
const int ledCount = 4;

// 记录每个LED的开关状态
bool ledStates[] = {false, false, false, false};

void setup() {
  for (int i = 0; i < ledCount; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
  
  Serial.begin(115200);
  Serial.println("启动成功");
}

void loop() {
  if (Serial.available() > 0) {
    char input = Serial.read();
    char index = input - '1';

    if (index >= 0 && index < ledCount) {
      // 翻转对应LED的状态
      ledStates[index] = !ledStates[index];
      digitalWrite(ledPins[index], ledStates[index] ? HIGH : LOW);
      
      // 输出当前状态到串口
      Serial.print("LED");
      Serial.print(input);
      Serial.print(" 已");
      Serial.println(ledStates[index] ? "打开" : "关闭");
    }
  }
}