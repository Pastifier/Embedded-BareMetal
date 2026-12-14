#include <avr/io.h>
#include <util/delay.h>

int main(void) {
	DDRB |= _BV(DDB5); // 1 << DDB5 /* set pin13 on Arduino UNO to OUTPUT */
	
	while (1) {
		PORTB |= _BV(PORTB5); /* write HIGH to pin13 */
		_delay_ms(300);
		PORTB &= ~_BV(PORTB5); /* you could also XOR, but that mucks up the register. Won't matter in this case.*/
		_delay_ms(300);
	}

	return 0;
}
