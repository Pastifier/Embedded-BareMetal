#ifndef UART_H
#define UART_H

#include <avr/common.h>
#include <avr/io.h>
#include <avr/sfr_defs.h>

static void uart9600(void) {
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

void RX_disable(void) { UCSR0B &= ~_BV(RXEN0); }
void RX_enable(void) { UCSR0B |= _BV(RXEN0); }

void UART_init(void) {
  uart9600();
  // activate tx/rx
  UCSR0B |= (_BV(TXEN0) | _BV(RXEN0) | _BV(RXCIE0));
  // select async mode using UCSR0C?
  UCSR0C |= (_BV(USBS0) | (3 << UCSZ00));
  SREG |= _BV(SREG_I);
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

#endif // !UART_H
