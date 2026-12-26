// IR UART link: transmitter.
// Sends every character typed in the Serial Monitor as flashes of an IR LED,
// using UART framing: start bit (0), 8 data bits (lowest first), stop bit (1).

const int BIT_TIME_US = 3000;  // must match the receiver; worked down to 1350 in the lab

int LEDpin = 13;
char myChar;

void setup() {
  Serial.begin(9600);
  pinMode(LEDpin, OUTPUT);
  digitalWrite(LEDpin, HIGH);  // the idle line is HIGH, so the LED stays on
}

void loop() {
  if (Serial.available() > 0) {
    myChar = Serial.read();

    // Start bit
    digitalWrite(LEDpin, LOW);
    delayMicroseconds(BIT_TIME_US);

    // Data bits, lowest bit first
    for (int i = 0; i < 8; i++) {
      int currentBit = bitRead(myChar, i);
      if (currentBit == 1) {
        digitalWrite(LEDpin, HIGH);
      } else {
        digitalWrite(LEDpin, LOW);
      }
      delayMicroseconds(BIT_TIME_US);
    }

    // Stop bit, which is also the idle state
    digitalWrite(LEDpin, HIGH);
    delayMicroseconds(BIT_TIME_US);
  }
}
