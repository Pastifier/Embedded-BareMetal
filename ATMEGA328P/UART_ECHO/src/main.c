#include "ringbuffer.h"
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/sfr_defs.h>
#include <stdint.h>
#include <util/atomic.h>
#include <util/delay.h>

static void uart115200(void) { // btw, i kept this as is cuz it's funny that
                               // 115200 is not allowed at double spd
#define BAUD 9600
#include <util/setbaud.h>
  UBRR0H = UBRRH_VALUE;
  UBRR0L = UBRRL_VALUE;
#if USE_2X
  UCSR0A |= _BV(U2X0);
#else
  UCSR0A &= ~_BV(U2X0);
#endif
#undef BAUD
}

void UART_init(void) {
  uart115200();
  // activate tx/rx
  UCSR0B |= (_BV(TXEN0) | _BV(RXEN0));
  // select async mode using UCSR0C?
  UCSR0C |= (_BV(USBS0) | (3 << UCSZ00));
}

void UART_Transmit(uint8_t data) {
  while (!(UCSR0A & _BV(UDRE0)))
    ;
  UDR0 = data;
}

uint8_t UART_Receive(void) {
  while (!(UCSR0A & _BV(RXC0)))
    ;
  return UDR0;
}

void UART_sendstr(
    const char *msg) { // Maybe I'll make it check the buffer continuously while
                       // RX is working and terminate strings upon URXC
  for (int i = 0; msg[i]; ++i) {
    UART_Transmit(msg[i]);
  }
}

int main(void) {
  UART_init();
  _delay_ms(2000);
  // while (1)
  UART_sendstr("Hello, world!");
  while (1)
    ;
}
