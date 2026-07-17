#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

const int outputPin = 18;
bool pinState = false;

void setup() {
  Serial.begin(115200);

  pinMode(outputPin, OUTPUT);
  digitalWrite(outputPin, LOW);

  SerialBT.begin("MyESP32");  // Bluetooth device name

  Serial.println("Bluetooth ready");
}

void loop() {
  if (SerialBT.available()) {
    String command = SerialBT.readStringUntil('\n');
    command.trim();

    if (command.equalsIgnoreCase("ON")) {
      pinState = true;
      digitalWrite(outputPin, HIGH);
      SerialBT.println("GPIO18 ON");
    }
    else if (command.equalsIgnoreCase("OFF")) {
      pinState = false;
      digitalWrite(outputPin, LOW);
      SerialBT.println("GPIO18 OFF");
    }
    else if (command.equalsIgnoreCase("TOGGLE")) {
      pinState = !pinState;
      digitalWrite(outputPin, pinState);
      SerialBT.println(pinState ? "GPIO18 ON" : "GPIO18 OFF");
    }
  }
}