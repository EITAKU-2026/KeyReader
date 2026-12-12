#ifndef KEY_READER_H
#define KEY_READER_H

#include <Arduino.h>

class KeyReader {
private:
  int rowNum = 4;
  int colNum = 4;
  int passBufferLong = 20;
  int buzzPin = 10;
  unsigned int buzzSoundFreq = 1000;
  
  int rowPins[8] = {9, 8, 7, 6, 0, 0, 0, 0}; 
  int colPins[8] = {5, 4, 3, 2, 0, 0, 0, 0};
  
  int enterPin = 11;
  int clearPin = 12;
  
  char KeyMap[8][8] = {
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'F','0','E','D'}
  };
  size_t mapRows = 4;
  size_t mapCols = 4;

  char lastKey = '\0';
  char currentKey = '\0';
  unsigned long lastTime = 0;
  const unsigned long debounceTime = 30; 

  unsigned long buzzerStartTime = 0;
  bool buzzerOn = false;
  const unsigned long buzzerDuration = 50; 

  unsigned long lastButtonTime = 0;
  unsigned long lastClearButtonTime = 0;
  const unsigned long buttonDebounceTime = 200; 

  char buffer[65] = ""; 
  int bufferIndex = 0;

  bool lastButtonState = HIGH;
  bool lastClearButtonState = HIGH;
  bool serialDebugEnabled = false;

public:
  void row(int num) {
    if (num >= 1 && num <= 8) rowNum = num;
  }
  void col(int num) {
    if (num >= 1 && num <= 8) colNum = num;
  }
  void passLong(int len) {
    if (len < 1) {
      passBufferLong = 1;
    } else if (len > static_cast<int>(sizeof(buffer) - 1)) {
      passBufferLong = sizeof(buffer) - 1;
    } else {
      passBufferLong = len;
    }
  }
  void buzzSound(int pin, unsigned int freq) {
    buzzPin = pin;
    buzzSoundFreq = (freq == 0) ? 1 : freq;
  }
  void serialDebug(bool enable) { serialDebugEnabled = enable; }
  
  void enterButton(int pin) { enterPin = pin; }
  void deleteButton(int pin) { clearPin = pin; }

  template <size_t N>
  void setRowPins(const int (&pins)[N]) {
    for (int i = 0; i < rowNum && i < static_cast<int>(N); i++) {
      rowPins[i] = pins[i];
    }
  }

  template <size_t N>
  void setColPins(const int (&pins)[N]) {
    for (int i = 0; i < colNum && i < static_cast<int>(N); i++) {
      colPins[i] = pins[i];
    }
  }
  
  template <size_t R, size_t C>
  void arrange(const char (&map)[R][C]) {
    mapRows = (R < 8) ? R : 8;
    mapCols = (C < 8) ? C : 8;
    for(size_t r=0; r<R && r<8; r++) {
      for(size_t c=0; c<C && c<8; c++) {
        KeyMap[r][c] = map[r][c];
      }
    }
  }

  bool pinsValid() const {
    int pins[20];
    int pinCount = 0;

    for (int i = 0; i < rowNum; i++) pins[pinCount++] = rowPins[i];
    for (int i = 0; i < colNum; i++) pins[pinCount++] = colPins[i];
    pins[pinCount++] = enterPin;
    pins[pinCount++] = clearPin;
    pins[pinCount++] = buzzPin;

    for (int i = 0; i < pinCount; i++) {
      for (int j = i + 1; j < pinCount; j++) {
        if (pins[i] == pins[j]) return false;
      }
    }
    return true;
  }

  bool mapValid() const {
    return mapRows == static_cast<size_t>(rowNum) &&
           mapCols == static_cast<size_t>(colNum);
  }

  bool begin() {
    if (!pinsValid() || !mapValid()) return false;

    pinMode(buzzPin, OUTPUT);
    pinMode(enterPin, INPUT_PULLUP);
    pinMode(clearPin, INPUT_PULLUP);
    for(int i = 0; i < rowNum; i++) pinMode(rowPins[i], INPUT_PULLUP);
    for(int i = 0; i < colNum; i++) {
      pinMode(colPins[i], OUTPUT);
      digitalWrite(colPins[i], HIGH);
    }
    return true;
  }

  bool read(String &outputTarget) {
    currentKey = '\0';

    for(int c = 0; c < colNum; c++) {
      digitalWrite(colPins[c], LOW);
      for(int r = 0; r < rowNum; r++) {
        if(digitalRead(rowPins[r]) == LOW) {
          currentKey = KeyMap[r][c];
        }
      }
      digitalWrite(colPins[c], HIGH);
    }

    if(currentKey != lastKey) {
      if(millis() - lastTime > debounceTime) {
        lastTime = millis();
        if(currentKey != '\0') {
          if(bufferIndex < passBufferLong &&
             bufferIndex < static_cast<int>(sizeof(buffer) - 1)) {
            buffer[bufferIndex] = currentKey;
            bufferIndex++;
            buffer[bufferIndex] = '\0';
          }
          if (serialDebugEnabled) Serial.print(F("*"));
          tone(buzzPin, buzzSoundFreq);
          buzzerStartTime = millis();
          buzzerOn = true;
        }
        lastKey = currentKey;
      }
    }

    bool isConfirmed = false;

    bool buttonState = digitalRead(enterPin);
    if(buttonState == LOW && lastButtonState == HIGH) {
      if(millis() - lastButtonTime > buttonDebounceTime) {
        lastButtonTime = millis();
        if(bufferIndex > 0) {
          outputTarget = String(buffer); 
          bufferIndex = 0;
          buffer[0] = '\0';
          isConfirmed = true; 

          // 決定ボタンでは基本周波数の2倍で鳴らす
          unsigned long confirmFreq =
            static_cast<unsigned long>(buzzSoundFreq) * 2UL;
          if (confirmFreq > 65535UL) confirmFreq = 65535UL;
          tone(buzzPin, static_cast<unsigned int>(confirmFreq));
          buzzerStartTime = millis();
          buzzerOn = true;
        }
      }
    }
    lastButtonState = buttonState;

    bool clearButtonState = digitalRead(clearPin);
    if(clearButtonState == LOW && lastClearButtonState == HIGH) {
      if(millis() - lastClearButtonTime > buttonDebounceTime) {
        lastClearButtonTime = millis();
        if(bufferIndex > 0) {
          bufferIndex = 0;
          buffer[0] = '\0';
          if (serialDebugEnabled) Serial.println(F("\n[CLEAR]"));
          unsigned int clearFreq = buzzSoundFreq / 2;
          if (clearFreq == 0) clearFreq = 1;
          tone(buzzPin, clearFreq);
          buzzerStartTime = millis();
          buzzerOn = true;
        }
      }
    }
    lastClearButtonState = clearButtonState;

    if(buzzerOn && millis() - buzzerStartTime > buzzerDuration) {
      noTone(buzzPin);
      buzzerOn = false;
    }

    return isConfirmed; 
  }
};

#endif
