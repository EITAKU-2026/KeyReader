#include <KeyReader.h>

// Usage example for KeyReader 1.x compatibility.
// The traditional read(String&) can be used in 2.0.0 as well.
KeyReader reader;
String input;

char keyMap[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'F', '0', 'E', 'D'}
};

int rowPins[] = {9, 8, 7, 6};
int colPins[] = {5, 4, 3, 2};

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

  if (!reader.begin()) {
    Serial.println(F("KeyReader configuration error"));
    while (true) delay(1000);
  }
}

void loop() {
  // On confirmation, the input is copied to input, and the internal input is cleared as before.
  if (reader.read(input)) {
    Serial.print(F("Confirmed input: "));
    Serial.println(input);
  }
}
