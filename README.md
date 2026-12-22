# KeyReader

Arduino向けのキーマトリクス入力ライブラリ。4×4〜8×8のキーマトリクスをスキャンし、入力文字列の蓄積、確定・クリアボタン、デバウンス、ブザーによる操作音をまとめて扱う。

## 特徴

- 4×4〜8×8のキーマトリクスに対応
- `millis()`を使ったノンブロッキング処理
- キー入力のデバウンス
- 最大64文字までの入力バッファ
- 独立した確定ボタンとクリアボタン
- 通常入力・クリア・確定で異なるブザー音
- キーマップの変更に対応

## 対応環境

Arduino AVR系およびESP32系での利用を想定している。ボードごとに利用できるGPIO、`tone()`の仕様、入力プルアップの挙動が異なるため、実際のボードで確認すること。

## インストール

Arduinoのライブラリフォルダに`KeyReader`フォルダを置く。標準的な構成は次のとおり。

```text
KeyReader/
├─ src/
│  └─ KeyReader.h
├─ examples/
│  └─ KeyReader_Test/
│     └─ KeyReader_Test.ino
├─ library.properties
├─ keywords.txt
├─ README.md
└─ LICENSE
```

## 最小例

```cpp
#include <KeyReader.h>

KeyReader reader;
String input;

char keyMap[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'F', '0', 'E', 'D'}
};

void setup() {
  Serial.begin(115200);

  reader.row(4);
  reader.col(4);
  reader.passLong(20);
  reader.buzzSound(10, 1000);

  int rowPins[] = {9, 8, 7, 6};
  int colPins[] = {5, 4, 3, 2};

  reader.setRowPins(rowPins);
  reader.setColPins(colPins);
  reader.enterButton(11);
  reader.deleteButton(12);
  reader.arrange(keyMap);

  if (!reader.begin()) {
    Serial.println("KeyReader configuration error");
  }
}

void loop() {
  if (reader.read(input)) {
    Serial.print("Confirmed: ");
    Serial.println(input);
  }
}
```

`begin()`は、ピンの重複や行列数とキーマップの不一致がある場合に`false`を返す。通常の設定では戻り値を使わずに呼び出してもよいが、公開するスケッチでは確認することを推奨する。

## 設定用API

| 関数 | 内容 |
|---|---|
| `row(number)` | 行数を1〜8に設定する。不正値は無視される。 |
| `col(number)` | 列数を1〜8に設定する。不正値は無視される。 |
| `passLong(length)` | 入力最大長を設定する。1〜64文字に制限される。 |
| `buzzSound(pin, frequency)` | ブザーのピンと通常入力音の周波数を設定する。0Hzは1Hzに補正される。 |
| `serialDebug(true/false)` | 内部のデバッグログを有効・無効にする。初期値は無効。 |
| `setRowPins(array)` | 行ピン配列を設定する。配列の実サイズを超えて読み込まない。 |
| `setColPins(array)` | 列ピン配列を設定する。配列の実サイズを超えて読み込まない。 |
| `enterButton(pin)` | 確定ボタンのピンを設定する。GND接続、`INPUT_PULLUP`を使用する。 |
| `deleteButton(pin)` | クリアボタンのピンを設定する。GND接続、`INPUT_PULLUP`を使用する。 |
| `arrange(map)` | キーマップを設定する。行列数とマップサイズを一致させる。 |
| `begin()` | ピンを初期化する。成功時は`true`、設定エラー時は`false`。 |
| `read(output)` | キー入力を継続的にスキャンする。確定時だけ`true`を返す。 |

## 入力の仕様

キーマトリクスの行ピンは`INPUT_PULLUP`、列ピンは出力として使用する。ボタンは押すとGNDに接続されるように配線する。行ピン、列ピン、確定ボタン、クリアボタン、ブザーには、同じGPIOを複数回割り当てないこと。

このライブラリは基本的に単一キー入力向けであり、複数キー同時押し、ゴーストキー除去、キーマトリクス用ダイオードの制御は行わない。

## ライセンス

KeyReaderは、`LICENSE`に記載された**KeyReader Non-Commercial License**の下で公開する。

非商用目的であれば、利用、コピー、改変、再配布ができる。改変版を再配布する場合は、変更内容を明示し、著作権表示・ライセンス文・免責事項を含めること。

商用利用、販売、有償配布、商用製品や商用サービスへの組み込みは禁止する。商用利用を希望する場合は、著作権者から事前に許可を得ること。

本ソフトウェアは無保証で提供される。詳細な条件と免責事項については、同梱の[LICENSE](LICENSE)を参照すること。

## 開発情報

- Version: 1.1.0
- Author: EITAKU-2026
- 初回製作日: 2026-12-12
- AIを補助的に利用して開発・改善した
