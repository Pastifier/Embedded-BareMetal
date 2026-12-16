# Journal - UART Echo Driver

## Plan

I want to be able to send and receive payloads to and from the chip.

1. Use the UART registers to configure BAUD rate (assuming it's possible)
2. Use the UART peripheral to send a payload to the computer via serial TX
3. Use the UART peripheral to read a payload from via serial RX and, optionally trigger an action

## Comments

- First things first, I need to consult the documentation to see which register I can use. I read something about a `UBBR` register somewhere, so probably start there.
- A quick Google search shows that using a ring buffer is a good way to go about this
- I've done something similar (the thread-safe queue in psniff) to this producer/consumer model; only, this time, it's on a single thread, and it uses interrupts instead.
