// IR UART link: receiver.
// Reads a photodiode on an analog pin, rebuilds the characters sent by
// transmitter.ino and prints them to the Serial Monitor.

const int BIT_TIME_US = 3000;  // must match the transmitter

int thresh = 700;  // readings were about 200 (LED off, 0) and 1010 (LED on, 1). Adjust to your setup.
bool isReceiving = false;
int sensorPin = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int lightValue = analogRead(sensorPin);

  // The idle line is lit, so a dark reading means a start bit
  if (!isReceiving && lightValue < thresh) {
    char receivedChar = 0;
    isReceiving = true;
    delayMicroseconds(BIT_TIME_US);  // skip the start bit

    for (int i = 0; i < 8; i++) {
      lightValue = analogRead(sensorPin);

      if (lightValue > thresh) {
        bitSet(receivedChar, i);
      }

      delayMicroseconds(BIT_TIME_US);
    }

    // No extra wait for the stop bit: going straight back to watching for the
    // next start bit re-synchronizes the receiver on every character.
    isReceiving = false;
    Serial.print(receivedChar);
  }
}
