#include <KeyReader.h>

#include <Wire.h>
// This example uses the Arduino Wire library (LGPL-2.1).
// Copyright (c) 2006 Nicholas Zambetti. All right reserved.

#include <LiquidCrystal_I2C.h>
//Copyright (c) 2025 Martin Kubovčík


// KeyReader 2.0.0 + I2C LCD 連携サンプル
KeyReader reader;
LiquidCrystal_I2C lcd(0x27, 16, 2);

char keyMap[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'F', '0', 'E', 'D'}
};

int rowPins[] = {9, 8, 7, 6};
int colPins[] = {5, 4, 3, 2};

void receiveInput(const char* input) {
  Serial.print(F("User function received: "));
  Serial.println(input);
}

void setup() {
  Serial.begin(115200);
  delay(200);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Waiting for pass");
  lcd.setCursor(0, 1);
  lcd.print("KeyReader boot");

  Serial.println(F("KeyReader 2.0.0 LCD sample"));

  reader.row(4);
  reader.col(4);
  reader.passLong(16); // 16文字LCDに合わせて最大文字数を16に設定
  reader.buzzSound(10, 1000);
  reader.serialDebug(false);

  reader.setRowPins(rowPins);
  reader.setColPins(colPins);
  reader.enterButton(11);
  reader.deleteButton(12);
  reader.arrange(keyMap);

  reader.setMaskMode(); // '*'でマスク表示

  if (!reader.pinsValid()) {
    Serial.println(F("ERROR: GPIO pins overlap."));
    while (true) delay(1000);
  }

  if (!reader.mapValid()) {
    Serial.println(F("ERROR: key map size does not match row/col settings."));
    while (true) delay(1000);
  }

  if (!reader.begin()) {
    Serial.println(F("ERROR: KeyReader initialization failed."));
    while (true) delay(1000);
  }

  delay(800); // 起動画面を少し見せる
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Mask mode!");
}

void loop() {
  reader.update();

  // 入力内容が変わったとき（空文字になった直後はLCDを上書きしない）
  if (reader.hasDisplayChanged()) {
    const char* disp = reader.showDisplay();
    if (strlen(disp) > 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(disp);
    }
    Serial.print(F("Display: "));
    Serial.println(disp);
  }

  // 確定ボタンが押されたら、2行目に確定した入力を表示
  if (reader.isConfirmed()) {
    Serial.print(F("Input: "));
    Serial.println(reader.getInput());
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Confirmed:");
    lcd.setCursor(0, 1);
    lcd.print(reader.getInput());
    
    receiveInput(reader.getInput());
    reader.clear(); // 内部バッファをリセットしても、上のif文で消されなくなる
  }

  // クリアボタンが押されたとき
  if (reader.wasCleared()) {
    Serial.println(F("Display should be cleared."));
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Cleared!");
  }
}
