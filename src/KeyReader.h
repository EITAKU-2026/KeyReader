#ifndef KEY_READER_H
#define KEY_READER_H

#include <Arduino.h>

class KeyReader {
private:
  static constexpr size_t MaxBufferLength = 64;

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

  char buffer[MaxBufferLength + 1] = "";
  char displayBuffer[MaxBufferLength + 1] = "";
  int bufferIndex = 0;

  bool lastButtonState = HIGH;
  bool lastClearButtonState = HIGH;
  bool serialDebugEnabled = false;

  bool maskMode = false;
  char maskCharacter = '*';

  bool confirmed = false;
  bool cleared = false;
  bool displayChanged = false;
  bool displayChangePending = false;

  void clearBuffer() {
    bufferIndex = 0;
    buffer[0] = '\0';
  }

  void makeDisplayBuffer() {
    for (int i = 0; i < bufferIndex; i++) {
      displayBuffer[i] = maskMode ? maskCharacter : buffer[i];
    }
    displayBuffer[bufferIndex] = '\0';
  }

  void startBuzzer(unsigned int frequency) {
    tone(buzzPin, frequency);
    buzzerStartTime = millis();
    buzzerOn = true;
  }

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
    } else if (len > static_cast<int>(MaxBufferLength)) {
      passBufferLong = MaxBufferLength;
    } else {
      passBufferLong = len;
    }
  }

  void buzzSound(int pin, unsigned int freq) {
    buzzPin = pin;
    buzzSoundFreq = (freq == 0) ? 1 : freq;
  }

  void serialDebug(bool enable) {
    serialDebugEnabled = enable;
  }

  void enterButton(int pin) {
    enterPin = pin;
  }

  void deleteButton(int pin) {
    clearPin = pin;
  }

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

    for (size_t r = 0; r < R && r < 8; r++) {
      for (size_t c = 0; c < C && c < 8; c++) {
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

    for (int i = 0; i < rowNum; i++) {
      pinMode(rowPins[i], INPUT_PULLUP);
    }

    for (int i = 0; i < colNum; i++) {
      pinMode(colPins[i], OUTPUT);
      digitalWrite(colPins[i], HIGH);
    }

    return true;
  }

  // 画面表示用のマスクモードを有効にする。
  // 引数を省略した場合は '*' を使用する。
  // 半角の表示可能な1文字を指定できる。
  void setMaskMode(char character = '*') {
    if (character < 0x21 || character > 0x7E) {
      character = '*';
    }

    if (!maskMode || maskCharacter != character) {
      displayChanged = true;
      displayChangePending = true;
    }

    maskMode = true;
    maskCharacter = character;
  }

  // マスクを解除し、showDisplay()が本物の入力を返すようにする。
  void setPlainMode() {
    if (maskMode) {
      displayChanged = true;
      displayChangePending = true;
    }
    maskMode = false;
  }

  bool isMaskMode() const {
    return maskMode;
  }

  // 入力をスキャンし、内部状態を更新する。
  void update() {
    confirmed = false;
    cleared = false;
    displayChanged = displayChangePending;
    displayChangePending = false;
    currentKey = '\0';

    for (int c = 0; c < colNum; c++) {
      digitalWrite(colPins[c], LOW);

      for (int r = 0; r < rowNum; r++) {
        if (digitalRead(rowPins[r]) == LOW) {
          currentKey = KeyMap[r][c];
        }
      }

      digitalWrite(colPins[c], HIGH);
    }

    if (currentKey != lastKey) {
      if (millis() - lastTime > debounceTime) {
        lastTime = millis();

        if (currentKey != '\0') {
          if (bufferIndex < passBufferLong &&
              bufferIndex < static_cast<int>(MaxBufferLength)) {
            buffer[bufferIndex] = currentKey;
            bufferIndex++;
            buffer[bufferIndex] = '\0';
            displayChanged = true;
          }

          if (serialDebugEnabled) Serial.print(F("*"));
          startBuzzer(buzzSoundFreq);
        }

        lastKey = currentKey;
      }
    }

    bool buttonState = digitalRead(enterPin);
    if (buttonState == LOW && lastButtonState == HIGH) {
      if (millis() - lastButtonTime > buttonDebounceTime) {
        lastButtonTime = millis();

        if (bufferIndex > 0) {
          confirmed = true;

          unsigned long confirmFreq =
            static_cast<unsigned long>(buzzSoundFreq) * 2UL;
          if (confirmFreq > 65535UL) confirmFreq = 65535UL;
          startBuzzer(static_cast<unsigned int>(confirmFreq));
        }
      }
    }
    lastButtonState = buttonState;

    bool clearButtonState = digitalRead(clearPin);
    if (clearButtonState == LOW && lastClearButtonState == HIGH) {
      if (millis() - lastClearButtonTime > buttonDebounceTime) {
        lastClearButtonTime = millis();

        if (bufferIndex > 0) {
          clearBuffer();
          cleared = true;
          displayChanged = true;

          if (serialDebugEnabled) Serial.println(F("\n[CLEAR]"));
          unsigned int clearFreq = buzzSoundFreq / 2;
          if (clearFreq == 0) clearFreq = 1;
          startBuzzer(clearFreq);
        }
      }
    }
    lastClearButtonState = clearButtonState;

    if (buzzerOn && millis() - buzzerStartTime > buzzerDuration) {
      noTone(buzzPin);
      buzzerOn = false;
    }
  }

  // 現在の本物の入力内容を返す。
  const char* getInput() const {
    return buffer;
  }

  // マスク設定に従った画面表示用の文字列を返す。
  // この関数は画面へ直接描画せず、文字列だけを返す。
  const char* showDisplay() {
    makeDisplayBuffer();
    return displayBuffer;
  }

  bool isConfirmed() const {
    return confirmed;
  }

  bool wasCleared() const {
    return cleared;
  }

  bool hasDisplayChanged() const {
    return displayChanged;
  }

  // プログラムから入力を消す。
  void clear() {
    if (bufferIndex > 0) {
      clearBuffer();
      displayChanged = true;
      displayChangePending = true;
    }
  }

  // 旧バージョン互換API。
  // 確定時にoutputTargetへコピーし、その後に内部入力を消す。
  bool read(String &outputTarget) {
    update();

    if (isConfirmed()) {
      outputTarget = String(getInput());
      clear();
      return true;
    }

    return false;
  }
};

#endif
