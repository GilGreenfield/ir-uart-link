# IR UART Link

Sends text from one Arduino to another as flashes of infrared light. The UART protocol is written from scratch in software, without the Arduino's hardware RX/TX pins.

![A Hebrew sentence typed on the transmitter side and the same sentence received on the other side](docs/message-sent-and-received.png)

*Top: the sentence typed on the transmitting side. Bottom: the same sentence printed by the receiving Arduino.*

## How it works

```
Serial Monitor -> Arduino 1 -> IR LED ~~~ light ~~~> photodiode -> Arduino 2 -> Serial Monitor
```

Each character is sent as one UART frame:

```
idle   start  b0  b1  b2  b3  b4  b5  b6  b7  stop   idle
 on     off   <------- 8 data bits ------->    on     on
```

1. **Transmitter.** Splits the character into bits, lowest first, and turns the LED on for 1 and off for 0, for a fixed time per bit.
2. **Receiver.** Watches the photodiode. When the light goes off, that is a start bit, so it reads 8 bits at the same pace and rebuilds the character.
3. **Threshold.** With the parts covered from ambient light, readings were about 200 with the LED off and 1010 with it on, so a threshold of 700 separates 0 from 1.

## Results

| Measurement | Result |
|---|---|
| Fastest reliable bit time | 1350 microseconds |
| Bit rate | About 740 bits per second |
| Longest reliable message | About 7 words |

## Known limitation

Messages longer than about 7 words arrive corrupted. The likely cause is the transmitter's 64-byte serial buffer: text arrives from the computer much faster than the LED can send it, so the buffer fills up and characters are lost. Hebrew letters take two bytes each, so the limit is reached sooner. Sending the message in smaller pieces should fix this; it has not been tested.

## Hardware

- 2 Arduino Uno boards
- IR LED with a 150 ohm resistor, on pin 13 of the transmitter
- IR photodiode, reverse biased, in series with a 47 kohm resistor to ground; the point between them goes to A0 of the receiver

<img src="docs/circuit.jpg" alt="The transmitter and receiver circuits on one breadboard" width="330"> <img src="docs/led-and-photodiode.jpg" alt="The clear IR LED facing the black photodiode" width="260">

*Left: the full circuit. Right: the IR LED (clear) facing the photodiode (black).*

## First prototype

Infrared light is invisible, so we first tested the idea with parts we could see working: a red LED facing a light-dependent resistor. Once the readings changed reliably with the LED, we switched to the IR parts.

<img src="docs/first-prototype.jpg" alt="The first prototype, with a red LED facing a light-dependent resistor" width="300">

## Running it

1. Upload `transmitter/transmitter.ino` to one Arduino and `receiver/receiver.ino` to the other.
2. Place the LED and the photodiode facing each other, close together, and cover them from sunlight.
3. Open a Serial Monitor for each board at 9600 baud and type a message on the transmitter's side.
4. If the text is garbled, print the photodiode readings and adjust `thresh` in the receiver.

`BIT_TIME_US` must be the same in both files. It is set to 3000, the value used for the message above.

## Credits

Built by Gil Greenfield and Shai Katz Knoll in the Hardware Lab course at Tel Aviv University, May 2026. The lab brief defined the task and the frame format.

The receiver code was recovered from a screenshot in the lab report, with the threshold taken from the report's text. Comments and the `BIT_TIME_US` constant were added later.
