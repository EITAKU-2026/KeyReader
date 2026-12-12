#include <KeyReader.h>

// KeyReaderの基本オブジェクトと、確定した入力を受け取る変数。
KeyReader reader;
String input;

// 4行×4列のキーマップ。
// reader.row() と reader.col() の設定値と一致させる。
char keyMap[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'F', '0', 'E', 'D'}
};

// 行ピンと列ピン。
int rowPins[] = {9, 8, 7, 6};
int colPins[] = {5, 4, 3, 2};

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println(F("KeyReader comprehensive test"));

  // 行数・列数を設定する。設定範囲は1〜8。
  reader.row(4);
  reader.col(4);

  // 入力バッファの最大長を設定する。設定範囲は1〜64文字。
  reader.passLong(20);

  // ブザーのGPIOと通常入力時の周波数を設定する。
  // クリア時は低い音、確定時は高い音で鳴る。
  reader.buzzSound(10, 1000);

  // ライブラリ内部のデバッグログを有効にする。
  // キー入力時に*、クリア時に[CLEAR]がSerialへ出力される。
  reader.serialDebug(true);

  // 行ピンと列ピンを設定する。
  // 配列の要素数はライブラリが自動取得する。
  reader.setRowPins(rowPins);
  reader.setColPins(colPins);

  // 独立した確定ボタンとクリアボタンを設定する。
  // ボタンは各GPIOとGNDの間に接続する。
  reader.enterButton(11);
  reader.deleteButton(12);

  // キーマップを設定する。
  reader.arrange(keyMap);

  // begin()の前に、設定内容を個別に確認する。
  if (!reader.pinsValid()) {
    Serial.println(F("ERROR: GPIO pins overlap."));
    while (true) {
      delay(1000);
    }
  }

  if (!reader.mapValid()) {
    Serial.println(F("ERROR: key map size does not match row/col settings."));
    while (true) {
      delay(1000);
    }
  }

  // GPIOを初期化する。
  // pinsValid()またはmapValid()に問題がある場合もfalseになる。
  if (!reader.begin()) {
    Serial.println(F("ERROR: KeyReader initialization failed."));
    while (true) {
      delay(1000);
    }
  }

  Serial.println(F("KeyReader is ready."));
  Serial.println(F("Type keys, press enter to confirm, or clear to erase."));
}

void loop() {
  // キーパッドと確定・クリアボタンを継続的にスキャンする。
  // 確定された瞬間だけtrueが返る。
  if (reader.read(input)) {
    Serial.println();
    Serial.print(F("Confirmed input: "));
    Serial.println(input);
  }
}
