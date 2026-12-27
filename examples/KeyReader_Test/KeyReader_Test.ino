#include <KeyReader.h>

// Comprehensive sample for KeyReader 2.0.0.
// KeyReader does not depend on any display library.
// Pass the string returned by showDisplay() to an LCD/OLED/TFT or other screen to display it.
KeyReader reader;

char keyMap[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'F', '0', 'E', 'D'}
};

int rowPins[] = {9, 8, 7, 6};
int colPins[] = {5, 4, 3, 2};

// User-side function called on confirmation.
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

  // With no argument, the display is masked with '*'.
  reader.setMaskMode();
  // For example, to use '!', do the following.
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
  // Read the input. Call repeatedly in loop().
  reader.update();

  // Update only when the screen display needs it.
  // For an LCD: lcd.print(reader.showDisplay());
  // For an OLED, pass reader.showDisplay() to the corresponding drawing function.
  if (reader.hasDisplayChanged()) {
    Serial.print(F("Display: "));
    Serial.println(reader.showDisplay());
  }

  // When the Enter button is pressed, pass the real input to your own function.
  if (reader.isConfirmed()) {
    Serial.print(F("Input: "));
    Serial.println(reader.getInput());

    receiveInput(reader.getInput());

    // After confirmation, clear the input from the program.
    reader.clear();
  }

  // Check that the Clear button was pressed.
  // The input itself has already been cleared inside KeyReader.
  if (reader.wasCleared()) {
    Serial.println(F("Display should be cleared."));
  }

  // To turn off masking, call the following from another operation, for example.
  // reader.setPlainMode();
}
