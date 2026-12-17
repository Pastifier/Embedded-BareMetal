# Journal - UART Echo Driver

## Plan

I want to be able to send and receive payloads to and from the chip.

1. Use the UART registers to configure BAUD rate (assuming it's possible)
2. Use the UART peripheral to send a payload to the computer via serial TX
3. Use the UART peripheral to read a payload from via serial RX and, optionally trigger an action

## Comments

- First things first, I need to consult the documentation to see which register I can use. I read something about a `UBBR` register somewhere, so probably start there. EDIT: it's UBRR lol
- A quick Google search shows that using a ring buffer is a good way to go about this
- I've done something similar (the thread-safe queue in psniff) to this producer/consumer model; only, this time, it's on a single thread, and it uses interrupts instead.

- I found a [table](https://www.arxterra.com/10-atmega328p-interrupts/#ATmega328P_Interrupt_Vector_Table) for the interrupts available in the ATMega328p. The ones I want to look for in the datasheet are:

| Address | Source | Definition | ASM Name
| ------------- | -------------- | -------------- | -------------- |
| 0x0024 | USART, RX | USART, Rx Complete | URXCaddr
| 0x0026 | USART, UDRE | USART, Data Register Empty | UDREaddr
| 0x0028 | USART, TX | USART, Tx Complete | UTXCaddr

- Okay. From what it looks like, the peripheral takes care of pretty much EVERYTHING except moving around the finished Tx/Rx data. I'm assuming that's what the interrupts are for, and I'm gonna go ahead and assume that they happen automatically or are triggered via the peripheral from both ends.

- Thought I should use `__asm volatile` for initialising USART, but that would increase error since `mov`ing is not technically available (type generic setting of register bits and write/read order concerns). Gonna stick to raw C.

- Apparently, I can [set the BAUD rate without having to manipulate the registers directly](https://www.nongnu.org/avr-libc/user-manual/group__util__setbaud.html). It's entirely using the C preprocesser!!

- I found a code snippet which helped in writing the init, but after ages of reading. Next time, look for a code example if available before reading too much lol

- Stopping for now and committing.

- I'm not satisfied with my understanding of the BAUD rate calculations, especially because the logic analyzer isn't showing values that make sense. Need to debug:
- The mode is asynchronous, so I'm going to have the mcu wait for a few seconds and start the capture before the first start bit.
- It worked! Make-a-sensei, make-a-sensei :)
![Transmit Success](../../Assets/UARTEchoDriver/TransmitSuccess.png)

- Okay, I don't have internet right now, so I don't really know what a ring buffer *actually* is, HOWEVER, it seems to me that it would look something like this:

```
buff
 [ 0xA 0xB 0xC ... 0xF ]
    ^
   ptr
```

Where `ptr` is used to write in a spot, and then it gets incremented until it reaches 0xF. In general terms, that would be:

```
ptr = startidx
write_to_buffer(ptr)
# inside write_to_buffer()
> ...
> ptr = (ptr + 1) % size
```

I guess I'll start with a minimal API for it, and then when I get a fuller picture of the ISR's that I'm going to write, I'll use the API... I wonder if those operations are gonna be atomic, I don't wanna assume anything lol

- Let me just commit the successful test first and then start implementing.

- My heart almost stopped. I tried "Hello, world!", and the data looked corrupted. Then, after some tinkering, I realised that the frequency was very small. 9600 bits per second at 20kHz capture rate can miss bits, apparently.
![Capturing at a low frequency](../../Assets/UARTEchoDriver/LowFreqCapture.png)
- Increasing the frequency solved the issue, obviously~
![Capture with increased frequency](../../Assets/UARTEchoDriver/HelloWorldSuccess.png)

- I still can't picture how interrupt service routines work outside of assembly. How do I inject into that address space..? Is it an already-defined function somewhere in the interrupt header (assuming one exists...)
- Looked into the interrupt header, it redirected me to the atomic header which contains a REALLY useful chunk of information that I would've otherwised missed. Hurray to low-level intuition... *now, we read even more*-
- Should be a good stopping point for today. This marks day one of working on the UART Echo Driver, I really hope it finishes tomorrow (it won't).

- Guess who's back... Me. It's me. Anyway:

- So, yesterday, we left off at atomic operations, but I kinda wanna put a hold on that to give the interrupt header a quick skim.
- Okay. It seems as though all I need to do is `ISR(<vector>)` according to the header file, so let's try that in a bit. I'll have the main thread continuously query the "ring buffer" and then TX whatever's in it
- On second thought... Hmm... Okay, okay. Something feels off with just doing that, let's think for a bit.

```
My program wants to echo whatever it receives. I just want to know what it's like to interact with the UART peripheral,
so I'm not gonna go ham with edge-case and error handling.

For this, I want to make a rule:
- Accept all characters until a new-line '\n' is received, Then parse.
Good, makes sense so far
- Echo back the line
Perfect
- (Optionally) parse the line and do something
```

- Okay. Funnily enough, I don't have any tool installed that could transmit UART, and I'm unaware of any utilities that do that, so I'm gonna have to wait until I have internet to test the thing, or write an esp-idf program that transmits commands, but I don't wanna potentially burn the ESP pins (Arduino logic HIGH is 5V whereas ESP 3V3) LOL

- Alright, I finished the first draft of the implementation. I just need a way to test it (other than manually filling the buffer).
- The problem with the logic analyzer is that the connection doesn't seem to be very consistent. Pulseview terminates the capture before I'm done, so I'm not sure what to do about that yet...
- For now, I'll just commit and think on it
- I wonder if I could write through the tty directly... Would it work? Does it assume a certain baud rate? I'm using 9600 in my code, but 115200 when uploading, does that affect it?
- I'll `echo stuff >> /dev/ttyACM0` while capture is on at a low frequency just to see if it triggers something
- Nonesense... And, it seems to reset the Arduino... I wonder if that's because the UART settings don't match...
- The payload is sent across 7750uS... The word "stuff" is 40 bits long with 1 start bit for each character (5) and 2 stop bits for each one (10). 40+15=55 -> 55bits/7750us
- or 1 stop bit for ... Man, there are too many options to consider with parity and all.
- Okay. Apparently, the TTL/USB-UART from the computer drives the Data Terminal Ready (DTR) line, which causes the chip to reset LOL. See, this one's NOT on me.
- Downloaded picocom.
- So many problems lol... Let's fix as many as we can

1. interrupt flag is apparently set to disabled on RESET
2. ATOMIC_BLOCK would reset that to its unset state because the init is inside it
3. ATOMIC_BLOCK isn't accounting for bits received while transmitting... I need to be more precise with my blocks, and perhaps, use the error flag registers.
4. The ring buffer is insanely convoluted, and upon further observation, separation of concerns needs to be implemented.

- Too many problems with the current design. I need to restructure.

## Implementation Notes (from datasheet, avr/interrupt.h, util/atomic.h)

> The USART has to be initialized before any communication can take place. The initialization process normally consists of
> setting the baud rate, setting frame format and enabling the transmitter or the receiver depending on the usage. For interrupt
> driven USART operation, the global interrupt flag should be cleared (and interrupts globally disabled) when doing the
> initialization.

> These macros operate via automatic manipulation of the Global
> Interrupt Status (I) bit of the SREG register. Exit paths from
> both block types are all managed automatically without the need
> for special considerations, i.e. the interrupt status will be
> restored to the same value it had when entering the respective
> block (unless ATOMIC_FORCEON or NONATOMIC_FORCEOFF are used).
> \warning The features in this header are implemented by means of
> a for loop.  This means that commands like \c break and \c continue
> that are located in an atomic block refer to the atomic for loop,
> not to a loop construct that hosts the atomic block.
