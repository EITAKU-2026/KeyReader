# KeyReader

A key matrix input library for Arduino. It scans key matrices from 4×4 to 8×8 and handles input string accumulation, Enter and Clear buttons, debouncing, and buzzer feedback sounds all together.

KeyReader **does not depend on any display library for LCD, OLED, TFT, etc.** KeyReader only provides the input as a string, so you can pass that string to whatever screen or display library you have and show it there.

## Features

- Supports key matrices from 4×4 to 8×8
- Non-blocking processing using `millis()`
- Key input debouncing
- Input buffer of up to 64 characters
- Independent Enter button and Clear button
- Different buzzer sounds for normal input, clear, and confirm
- Supports changing the key map
- Separates input processing from screen display
- Supports masked display with `*` and other characters
- Can be connected to LCD, OLED, TFT, custom GUIs, serial output, etc.
- The `read(String&)` from older versions is also available as a compatibility API

## Supported Environments

Intended for use with Arduino AVR and ESP32 boards. The available GPIOs, the specifications of `tone()`, and the behavior of input pull-ups differ from board to board, so check them on your actual board.

## Installation

Place the `KeyReader` folder in the Arduino libraries folder.

## About Display Libraries

KeyReader does not have any particular display library built in.

This does not mean that it "does not support screen display." On the contrary, because it does not depend on a display library, it can be connected to whatever screen you have.

KeyReader does not draw directly to the screen; instead, `showDisplay()` returns a string for display. You pass that string to your own display library.

```cpp
lcd.print(reader.showDisplay());
oled.drawString(0, 0, reader.showDisplay());
tft.drawString(reader.showDisplay(), 10, 10);
Serial.println(reader.showDisplay());
```

In this way, KeyReader can be used with any display library that can receive and display a string. For the drawing commands of each screen, follow the usage of the respective display library.

## Basic Usage Example for 2.0.2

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

  // With no argument, the display is masked with '*'.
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

  // Redraw the screen only when the display content has changed.
  // For an LCD, pass it to lcd.print; for an OLED, to the corresponding display function.
  if (reader.hasDisplayChanged()) {
    Serial.print("Display: ");
    Serial.println(reader.showDisplay());
  }

  // On confirmation, the real input can be passed to your own function.
  if (reader.isConfirmed()) {
    receiveInput(reader.getInput());
    reader.clear();
  }

  // You can check whether the Clear button was pressed.
  if (reader.wasCleared()) {
    Serial.println("Display should be cleared.");
  }
}
```

## Masked Display

```cpp
reader.setMaskMode();       // Displays as ****. The default symbol is '*'
reader.setMaskMode('!');    // Displays as !!!!
reader.setMaskMode('a');    // Displays as aaaa
reader.setPlainMode();      // Displays the real input, such as 1234
```

`setMaskMode()` only affects the screen display; the real input returned by `getInput()` does not change.

```cpp
reader.setMaskMode();

// For the screen: ****
Serial.println(reader.showDisplay());

// For processing: 1234
Serial.println(reader.getInput());
```

You can specify a single printable half-width character as the mask symbol. If none is specified, or if a non-printable character is specified, `*` is used.

## 2.0.2 API

| Function | Description |
|---|---|
| `update()` | Checks the key matrix, Enter button, and Clear button and updates the internal state. Call it repeatedly in `loop()`. |
| `getInput()` | Returns the current real input as `const char*`. Not affected by masked display. |
| `showDisplay()` | Returns the string for screen display, according to the mask setting, as `const char*`. Does not draw directly to the screen. |
| `setMaskMode()` | Enables masked display. If the argument is omitted, `*` is used. |
| `setMaskMode(character)` | Masks the display with the specified single half-width character. |
| `setPlainMode()` | Disables masked display so that `showDisplay()` returns the real input. |
| `isConfirmed()` | Returns whether the Enter button was pressed in the most recent `update()`. |
| `wasCleared()` | Returns whether the Clear button was pressed in the most recent `update()`. |
| `clear()` | Clears the input from your program. |
| `hasDisplayChanged()` | Returns whether the most recent `update()` made a screen display update necessary. |
| `read(output)` | 1.x compatibility API. On confirmation, copies to `output` and clears the internal input. |

## Usage Example for Older Version Compatibility

`read(String&)` can still be used as before.

```cpp
String input;

void loop() {
  if (reader.read(input)) {
    Serial.println(input);
  }
}
```

With the old API, when the Enter button is pressed, the input is copied to a `String`, after which the input inside KeyReader is cleared. With the new 2.0.1 API, use the content with `getInput()` after confirmation, and call `clear()` when needed.

## Input Specifications

The row pins of the key matrix are used as `INPUT_PULLUP`, and the column pins are used as outputs. Wire the buttons so that they connect to GND when pressed. Do not assign the same GPIO more than once among the row pins, column pins, Enter button, Clear button, and buzzer.

This library is basically intended for single-key input and does not handle simultaneous multiple key presses, ghost key elimination, or control of key matrix diodes.

## License

KeyReader is released under the **MIT License** described in `LICENSE`.

The MIT License permits personal and commercial use, and allows use, copying, modification, redistribution, sale, and incorporation into other software, on the condition that the copyright notice and license text are retained.

This software is provided without warranty. For detailed terms and disclaimers, see the included [LICENSE](LICENSE).

## Development Information

- Version: 2.0.2
- Author: EITAKU-2026
- Date first created: 2026-12-12
- Developed and improved with the supplementary use of AI

## Operation Check

- Operation of the sample program KeyReader_Test.ino has been verified on an Arduino UNO R4 WiFi
