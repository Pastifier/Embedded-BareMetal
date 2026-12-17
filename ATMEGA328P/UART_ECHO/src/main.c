#include "ringbuffer.h"
#include "uart.h"
#include <util/atomic.h>
#include <util/delay.h>

ISR(USART_RX_vect) { write_to_buffer(UDR0); }

int main(void) {
  (void)UART_Receive();

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    UART_init();
    _delay_ms(2000);
    UART_sendstr("Send me something, bro... Please... I haven't talked to "
                 "someone in ages..!");
    _delay_ms(10);
  }
  while (1) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      volatile uint8_t *newlineAddr = read_from_buffer();
      if (newlineAddr && *newlineAddr == '\n') {
        int lineSize = get_line_size(newlineAddr);
        int lineIdx = get_line_idx();
        for (int i = 0; i < lineSize; ++i) {
          UART_Transmit(get_next_char(lineIdx, i));
        }
      }
      if (get_char_count() > 512) {
        UART_sendstr("Nah, bro. Too long.\nClearing buffer...");
        clear_buffer();
        UART_sendstr("Aite. Send stuff");
      }
    }
  }
}
