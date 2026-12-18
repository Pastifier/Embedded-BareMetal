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
- I found a way to manually set the baudrate. picocom seems to hang when I have it open. Well, at least the overflow check works lol...
![overflow check](../../Assets/UARTEchoDriver/TooManyBytes.png)
- Another thing, I realised that the read_from_buff function doesn't have a condition lol
- Okay, so. Apparently, there's 32K bytes of flash alone, so pointers are most definitely at least 16-bit... Meaning all pointer operations (my guess) will require atomic blocks...
- I'm changing everything I can get away with to `uint8_t`. Also, I'm gonna limit the line size to a number that can actually fit in a `uint8_t`
- Currently, my implementation assumes 16-bit pointer-arithmetic. I'm not sure how truncation works in AVR. I'll have the get_line_size and get_read_idx functions return an 8-bit value, that shouldn't require copying because an 8-bit CPU would have to use two registers to store a 16-bit value either way, and there should be an instruction to just look at the [L:H] bits of your choice (like the UBRR "register").
- Also... I'm not sure the wrap-around arithmetic is correct either, something looks off LOL
- Another thing I'm worried about is the sheer amount of atomic blocks. Technically speaking, if I have the read and write indeces be 8-bit variables, I wouldn't have to use the modulo operation. I wonder if the compiler would optimise for that or not. (Actually, I think it wouldn't cuz they're volatile).
- Wait, does `return` exit the whole function or just the scope... -_-   Need to test that too lol
- Does the source compile into 16-bit operations when doing indirection..?
- Wait, the datasheet says that the instructions are 16 or 32 bits wide. I know that doesn't necessarily mean the CPU itself is 16/32 bits, but where did I come with the conclusion that it's 8-bit to begin with? Need to confirm.
- Confirmed. It's 8-bit. Added it to implementation notes.
- I'm really not sure how I can confirm the claim that the pointers are 16-bit... Maybe if I use sizeof and echo it somehow.
- Okay. I'm starting to really like UART Tx, look!
![Sizof pointer](../../Assets/UARTEchoDriver/SizeofPtr.png)

```c
  UART_sendstr("\nSend me something, bro...\nPlease...\nI haven't talked to "
               "someone in ages..!\nTest num: ");
  UART_sendnum(16);
  UART_sendstr("\nSizeof ptr: ");
  UART_sendnum(sizeof(uint8_t *));
  UART_Transmit('\n');
```

- Size of `uint16_t` outputs `'2'`. Which means that it's in multiples of 8-bits. A 16-bit value is two 8-bit registers. Which all makes sense. Assuming the uint macros are to be trusted, pointers are 16-bits!
- The thing that makes me suspect that my assumption regarding indirection and index operations is true is this:

```asm
0000017e <write_to_buffer>:
 17e:   9f b7           in      r25, 0x3f       ; 63
 180:   f8 94           cli
 182:   20 91 89 01     lds     r18, 0x0189     ; 0x800189 <cCount>
 186:   30 91 8a 01     lds     r19, 0x018A     ; 0x80018a <cCount+0x1>
 18a:   2f 5f           subi    r18, 0xFF       ; 255
 18c:   3f 4f           sbci    r19, 0xFF       ; 255
 18e:   30 93 8a 01     sts     0x018A, r19     ; 0x80018a <cCount+0x1>
 192:   20 93 89 01     sts     0x0189, r18     ; 0x800189 <cCount>
 196:   9f bf           out     0x3f, r25       ; 63
 198:   e0 91 8c 01     lds     r30, 0x018C     ; 0x80018c <writeIdx>
 19c:   f0 e0           ldi     r31, 0x00       ; 0
 19e:   e3 57           subi    r30, 0x73       ; 115
 1a0:   fe 4f           sbci    r31, 0xFE       ; 254
 1a2:   80 83           st      Z, r24
 1a4:   80 91 8c 01     lds     r24, 0x018C     ; 0x80018c <writeIdx>
 1a8:   8f 5f           subi    r24, 0xFF       ; 255
 1aa:   80 93 8c 01     sts     0x018C, r24     ; 0x80018c <writeIdx>
 1ae:   08 95           ret
```

- Notice how operations on writeIdx are done two registers at a time for loading `lds/ldi`
- Same with readIdx in read_from_buffer:

```asm
 1da:   80 91 8b 01     lds     r24, 0x018B     ; 0x80018b <readIdx>
 1de:   90 e0           ldi     r25, 0x00       ; 0
 1e0:   83 57           subi    r24, 0x73       ; 115
 1e2:   9e 4f           sbci    r25, 0xFE       ; 254
```

- I don't see sei anywhere, so I'm not sure if the atomic blocks are placed correctly...
- Never mind, 0x3F (SREG) is being stored and out'd, which is in line with the promise made in `util/atomic.h`
- I'll put the accesses in atomic blocks as well then.
- I wonder if it's actually the case. I think I want to use a preincrement to see if the instructions would give "inc"
- Okay, it's doing a weird thing where it's subtracting the immediate UINT8_MAX to add 1 instead of inc, but both are one clock cycle, so eh. I don't care. What's really bugging me is that it's loading from sram and that FEELS like a wasted instruction if I had thought about my program's memory layout better...

- Time to test whether reception works properly

```c
uint8_t UART_Receive(void) {
  while (!(UCSR0A & _BV(RXC0)))
    ;
  uint8_t ret = UDR0;
  UART_Transmit(ret);
  return ret;
}
```

- Okay. Seems to work

- Hngh...
![Buffer isn't tracking properly](../../Assets/UARTEchoDriver/DuplicationNation.png)
- It's clearing alright, but something's not updating properly. I'm assuming it's the read pointer
- Also, I get it now, indirection isn't an issue for concurrency. The problem is shared variable reads
- IT WORKS OMG IT WORKS IT FINALLY WORKED THREE DAYS OF THIS AHAHAHAHAHHA
![WORKS](../../Assets/UARTEchoDriver/WORKS.png)
- Now, testing huge payload
![Good enough for now!](../../Assets/UARTEchoDriver/GoodEnoughForNow.png)

## Final Thoughts
Man, oh, man: what a project! This was genuinely frustrating in the most beautiful way. I feel way more confident in my ability to write code solely from concept. The whole ring-buffer thing seems overkill for what I'm trying to do. I'll revise this when I get to the STM32/ESP32 sections with a more robust error-handling design.

## Things I Would Work On
As I said, I allocated three days for this project, and I didn't have internet for most of that time period. I think I still need to work on my debugging without a debugger available. I never appreciated GDB more in my entire life. Another thing I want to work on is the error handling. I chose a ring buffer because I thought I'd have to buffer commands while stuff is happening in the main thread, but I never got to that point, so I didn't really have to check for dropped bits, and I didn't use the UART error flags provided by the chip. For Emran's attention-to-detail standards, this project isn't quite up there. I did, however, have very limited time, so: there's that! (cope)


## Implementation Notes (from datasheet, avr/interrupt.h, util/atomic.h)

> The Atmel® ATmega328P is a low-power CMOS 8-bit microcontroller based on the AVR® enhanced RISC architecture. By
> executing powerful instructions in a single clock cycle, the ATmega328P achieves throughputs approaching 1MIPS per MHz
> allowing the system designer to optimize power consumption versus processing speed.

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
