# KeyReader

Arduino向けのキーマトリクス入力ライブラリ。4×4〜8×8のキーマトリクスをスキャンし、入力文字列の蓄積、確定・クリアボタン、デバウンス、ブザーによる操作音をまとめて扱う。

KeyReaderは、**LCD、OLED、TFTなどの画面ライブラリに依存しない**。KeyReaderは入力を文字列として提供するだけなので、利用者が持っている画面や画面用ライブラリへ、その文字列を渡して表示できる。

## 特徴

- 4×4〜8×8のキーマトリクスに対応
- `millis()`を使ったノンブロッキング処理
- キー入力のデバウンス
- 最大64文字までの入力バッファ
- 独立した確定ボタンとクリアボタン
- 通常入力・クリア・確定で異なるブザー音
- キーマップの変更に対応
- 入力処理と画面表示を分離
- `*`などのマスク表示に対応
- LCD、OLED、TFT、独自GUI、シリアル表示などに接続可能
- 旧バージョンの`read(String&)`も互換APIとして利用可能

## 対応環境

Arduino AVR系およびESP32系での利用を想定している。ボードごとに利用できるGPIO、`tone()`の仕様、入力プルアップの挙動が異なるため、実際のボードで確認すること。

## インストール

Arduinoのライブラリフォルダに`KeyReader`フォルダを置く。

## 画面ライブラリについて

KeyReaderには、特定の画面ライブラリを組み込んでいない。

これは「画面表示に対応していない」という意味ではない。逆に、画面ライブラリへ依存しないため、利用者が持っている画面に接続できる。

KeyReaderは画面へ直接描画せず、`showDisplay()`で表示用の文字列を返す。利用者は、その文字列を自分の画面ライブラリへ渡す。

```cpp
lcd.print(reader.showDisplay());
oled.drawString(0, 0, reader.showDisplay());
tft.drawString(reader.showDisplay(), 10, 10);
Serial.println(reader.showDisplay());
```

このように、文字列を受け取って表示できる画面ライブラリであれば、KeyReaderを利用できる。画面ごとの描画命令は、それぞれの画面ライブラリの使い方に従う。

## 2.0.1の基本的な使用例

```cpp
#include <KeyReader.h>

KeyReader reader;

char keyMap[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'F', '0', 'E', 'D'}
};

int rowPins[] = {9, 8, 7, 6};
int colPins[] = {5, 4, 3, 2};

void receiveInput(const char* input) {
  Serial.print("User function received: ");
  Serial.println(input);
}

void setup() {
  Serial.begin(115200);

  reader.row(4);
  reader.col(4);
  reader.passLong(20);
  reader.buzzSound(10, 1000);
  reader.setRowPins(rowPins);
  reader.setColPins(colPins);
  reader.enterButton(11);
  reader.deleteButton(12);
  reader.arrange(keyMap);

  // 引数なしなら'*'でマスク表示する。
  reader.setMaskMode();

  if (!reader.begin()) {
    Serial.println("KeyReader configuration error");
    while (true) {
      delay(1000);
    }
  }
}

void loop() {
  reader.update();

  // 画面表示が変化したときだけ画面を書き換える。
  // LCDならlcd.print、OLEDなら対応する表示関数へ渡す。
  if (reader.hasDisplayChanged()) {
    Serial.print("Display: ");
    Serial.println(reader.showDisplay());
  }

  // 確定時は本物の入力内容を利用者の関数へ渡せる。
  if (reader.isConfirmed()) {
    receiveInput(reader.getInput());
    reader.clear();
  }

  // クリアボタンが押されたことを確認できる。
  if (reader.wasCleared()) {
    Serial.println("Display should be cleared.");
  }
}
```

## マスク表示

```cpp
reader.setMaskMode();       // **** と表示する。初期記号は'*'
reader.setMaskMode('!');    // !!!! と表示する
reader.setMaskMode('a');    // aaaa と表示する
reader.setPlainMode();      // 1234のように本物の入力を表示する
```

`setMaskMode()`で設定されるのは画面表示だけであり、`getInput()`が返す本物の入力内容は変わらない。

```cpp
reader.setMaskMode();

// 画面用: ****
Serial.println(reader.showDisplay());

// 処理用: 1234
Serial.println(reader.getInput());
```

マスク記号には半角の表示可能な1文字を指定できる。指定しない場合や、表示できない文字を指定した場合は`*`になる。

## 2.0.1 API

| 関数 | 内容 |
|---|---|
| `update()` | キーマトリクス、確定ボタン、クリアボタンを確認して内部状態を更新する。`loop()`で繰り返し呼ぶ。 |
| `getInput()` | 現在の本物の入力内容を`const char*`で返す。マスク表示の影響を受けない。 |
| `showDisplay()` | マスク設定に従った画面表示用の文字列を`const char*`で返す。画面へ直接描画はしない。 |
| `setMaskMode()` | マスク表示を有効にする。引数を省略すると`*`を使う。 |
| `setMaskMode(character)` | 指定した半角1文字でマスク表示する。 |
| `setPlainMode()` | マスク表示を解除し、`showDisplay()`が本物の入力を返すようにする。 |
| `isConfirmed()` | 直前の`update()`で確定ボタンが押されたかを返す。 |
| `wasCleared()` | 直前の`update()`でクリアボタンが押されたかを返す。 |
| `clear()` | プログラムから入力内容を消す。 |
| `hasDisplayChanged()` | 直前の`update()`で画面表示の更新が必要になったかを返す。 |
| `read(output)` | 1.x互換API。確定時に`output`へコピーし、内部入力を消す。 |

## 旧バージョン互換の使用例

従来どおり、`read(String&)`も利用できる。

```cpp
String input;

void loop() {
  if (reader.read(input)) {
    Serial.println(input);
  }
}
```

旧APIでは、確定ボタンが押されると入力内容が`String`へコピーされ、その後にKeyReader内部の入力が消える。2.0.1の新APIでは、確定後に`getInput()`で内容を使い、必要なタイミングで`clear()`を呼ぶ。

## 入力の仕様

キーマトリクスの行ピンは`INPUT_PULLUP`、列ピンは出力として使用する。ボタンは押すとGNDに接続されるように配線する。行ピン、列ピン、確定ボタン、クリアボタン、ブザーには、同じGPIOを複数回割り当てないこと。

このライブラリは基本的に単一キー入力向けであり、複数キー同時押し、ゴーストキー除去、キーマトリクス用ダイオードの制御は行わない。

## ライセンス

KeyReaderは、`LICENSE`に記載された**MIT License**の下で公開する。

MIT Licenseでは、著作権表示とライセンス文を残すことを条件に、個人利用・商用利用、利用、コピー、改変、再配布、販売、他のソフトウェアへの組み込みが認められる。

本ソフトウェアは無保証で提供される。詳細な条件と免責事項については、同梱の[LICENSE](LICENSE)を参照すること。

## 開発情報

- Version: 2.0.1
- Author: EITAKU-2026
- 初回製作日: 2026-12-12
- AIを補助的に利用して開発・改善した

## 動作確認

- Arduino UNO R4 WiFi上でサンプルプログラムの KeyReader_Test.ino の動作確認済み
- Arduino UNO R4 WiFi上でサンプルプログラムの KeyReader_I2C_LCD_Display.inoの動作確認済み

※reader.clear() を呼ぶと hasDisplayChanged() も反応して空文字を返すため、LCDへの表示は注意が必要

