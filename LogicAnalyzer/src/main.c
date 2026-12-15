#include <avr/io.h>
#include <avr/sfr_defs.h>
#include <util/delay.h>

int main(void) {
  DDRB |= _BV(DDB5);

  while (1) {
    PORTB |= _BV(PB5); // pin13
    _delay_ms(1);
    PORTB &= ~_BV(PB5); // pin13
    _delay_ms(1);
  }
}
