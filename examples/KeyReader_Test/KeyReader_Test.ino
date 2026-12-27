#include <KeyReader.h>

// KeyReader 2.0.0の総合サンプル。
// KeyReaderは画面ライブラリへ依存しない。
// showDisplay()が返す文字列を、LCD/OLED/TFTなどの画面へ渡して表示する。
KeyReader reader;

char keyMap[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'F', '0', 'E', 'D'}
};

int rowPins[] = {9, 8, 7, 6};
int colPins[] = {5, 4, 3, 2};

// 確定時に呼び出す、利用者側の関数。
void receiveInput(const char* input) {
  Serial.print(F("User function received: "));
  Serial.println(input);
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println(F("KeyReader 2.0.0 comprehensive test"));

  reader.row(4);
  reader.col(4);
  reader.passLong(20);
  reader.buzzSound(10, 1000);
  reader.serialDebug(false);

  reader.setRowPins(rowPins);
  reader.setColPins(colPins);
  reader.enterButton(11);
  reader.deleteButton(12);
  reader.arrange(keyMap);

  // 引数なしなら'*'でマスク表示する。
  reader.setMaskMode();
  // 例えば'!'にしたい場合は次のようにする。
  // reader.setMaskMode('!');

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

  Serial.println(F("KeyReader is ready."));
  Serial.println(F("Mask mode: *"));
  Serial.println(F("Type keys, press enter to confirm, or clear to erase."));
}

void loop() {
  // 入力を読む。loop()で繰り返し呼ぶ。
  reader.update();

  // 画面表示が必要なときだけ更新する。
  // LCDならlcd.print(reader.showDisplay());
  // OLEDなら対応する描画関数へreader.showDisplay()を渡す。
  if (reader.hasDisplayChanged()) {
    Serial.print(F("Display: "));
    Serial.println(reader.showDisplay());
  }

  // 確定ボタンが押されたら、本物の入力を利用者の関数へ渡す。
  if (reader.isConfirmed()) {
    Serial.print(F("Input: "));
    Serial.println(reader.getInput());

    receiveInput(reader.getInput());

    // 確定後にプログラムから入力を消す。
    reader.clear();
  }

  // クリアボタンが押されたことを確認する。
  // 入力自体はKeyReader内部ですでに消えている。
  if (reader.wasCleared()) {
    Serial.println(F("Display should be cleared."));
  }

  // マスクを解除したい場合は、例えば別の操作から次を呼ぶ。
  // reader.setPlainMode();
}
