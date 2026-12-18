# Embedded-BareMetal

Playing around with Baremetal Embedded Programming in MCU's such as ESP32, STM32, and ATMEGA/PIC. Why? Because I love firmware; sue me.
> [!NOTE]
> I do have experience working with Arduino, PIC, ESP32, Jetson Orin Nano, and RPi (in their respective environments), not to mention systems-level programming in C. This is NOT a guide, nor is it an accurate representation of someone who'd be doing this from scratch, only a document-and-showcase.

# Projects

<details>
  <summary>Arduino UNO (ATMEGA328P): Blink On-Board LED</summary>

> I started with the ATMEGA328P because it is relatively simple, and doesn't have too many instructions. I do not intend on thoroughly covering the chip in its entire functionality, this is simply a gateway into a broader horizon.

[Source code](https://github.com/Pastifier/Embedded-BareMetal/tree/main/BlinkLed)

## AI Usage

- Google AI summary

## Learning outcomes

- avr-gcc and avrdude usage (basic)
- Working with registers directly, although, it is one-to-one with PIC on MPLAB XC8 as far as I can tell, so not much new here
- `$HOME/.avrduderc` to set defaults

## References

- [Introduction to Baremetal on the Arduino UNO](https://www.hackster.io/milanistef/introduction-to-bare-metal-programming-in-arduino-uno-f3e2b4#toc-install-the-tools-2)
- [AVR Libc Documentation](https://www.nongnu.org/avr-libc/user-manual/index.html)
- Atmel-7810-Automotive-Microcontrollers-ATmega328P_Datasheet (To get a general idea of the chip)

</details>

<details>
    <summary>Logic Analyzer: Testing Functionality</summary>

> Using the logic analyzer, I aim to capture samples from the Arduino UNO pins directly
> without the Arduino IDE or using sketches (baremetal)

[Source Code](https://github.com/Pastifier/Embedded-BareMetal/tree/main/LogicAnalyzer)

## AI Usage

- Google AI summary

## Learning outcomes

- Basic usage of logic analyzer to capture samples
- Installing the correct driver using zadig

## Media

![First test](./Assets/LogicAnalyzer/FirstDataGraph.png)
![Using logic analyzer to read very fast signals](./Assets/LogicAnalyzer/VeryFast.png)

## References

- [Arduino UNO Pinout](https://content.arduino.cc/assets/A000066-full-pinout.pdf)

</details>

<details>
  <summary>UART Ring-Buffer Echo Driver</summary>

> Using the UART peripheral, I aim to send, receive, and parse data to trigger an action
> (e.g. "drive PB5 -> HIGH")

[Source Code](https://github.com/Pastifier/Embedded-BareMetal/tree/main/ATMEGA328P/UART_ECHO)

## AI Usage

- Google AI Summary
- ChatGPT&Claude to explain the USART0 diagram (pg 144)

## Learning Outcomes

- UART working principles
- RS-232
- Interrupt Service Routine (ISR)
- Interrupt Vector Table (IVR)
- Using Logic Analyzer to verify data integrity
- TLL/USB-UART (DTR line)
- Atomic operations/operations on shared-registers
- Using stty to connect to serial
- Interrupt/main-routine-driven Consumer-Producer model

## Media

![Transmit Success](./Assets/UARTEchoDriver/TransmitSuccess.png)
![text](./Assets/UARTEchoDriver/LowFreqCapture.png)
![text](./Assets/UARTEchoDriver/SizeofPtr.png)
![text](./Assets/UARTEchoDriver/DuplicationNation.png)
![text](./Assets/UARTEchoDriver/WORKS.png)
![text](./Assets/UARTEchoDriver/GoodEnoughForNow.png)

## References

- [Arduino UNO Pinout](https://content.arduino.cc/assets/A000066-full-pinout.pdf)
- [AVR Libc Documentation](https://www.nongnu.org/avr-libc/user-manual/index.html)
- Atmel-7810-Automotive-Microcontrollers-ATmega328P_Datasheet (To get a general idea of the chip)
- [Article: ATMega Interrupts](https://www.arxterra.com/10-atmega328p-interrupts/)
- [AVR Libc Set Baud Utility](https://www.nongnu.org/avr-libc/user-manual/group__util__setbaud.html)
- [Rohde Schwartz Understanding UART](https://www.rohde-schwarz.com/us/products/test-and-measurement/essentials-test-equipment/rs-essentials-digital-oscilloscopes/understanding-uart_254524.html)

</details>
