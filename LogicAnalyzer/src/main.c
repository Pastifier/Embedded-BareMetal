#include <avr/io.h>
#include <avr/sfr_defs.h>
#include <stdint.h>
#include <util/delay.h>

#define PORTB_USED_MASK 0b00111111 // pins(8-13)
#define PORTD_USED_MASK 0b00001100 // idw touch tx/rx lol

int main(void) {
  DDRB |= PORTB_USED_MASK;
  DDRD |= PORTD_USED_MASK;

  PORTB = (PORTB & ~PORTB_USED_MASK) | 0b00010101;
  PORTD = (PORTD & ~PORTD_USED_MASK) | 0b00001000;

  while (1) {
    PORTB ^= PORTB_USED_MASK;
    PORTD ^= PORTD_USED_MASK;
    _delay_ms(1);
  }
}
