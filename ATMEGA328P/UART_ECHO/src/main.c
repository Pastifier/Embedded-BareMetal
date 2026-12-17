#include "ringbuffer.h"
#include "uart.h"
#include <stdint.h>
#include <util/atomic.h>
#include <util/delay.h>

volatile uint8_t overflowFlag = 0;

ISR(USART_RX_vect) {
  write_to_buffer(UDR0);
  if (get_char_count() > 512) {
    overflowFlag = 1;
  }
}

int main(void) {
  UART_init();
  RX_disable();
  _delay_ms(2000);
  UART_sendstr("Send me something, bro... Please... I haven't talked to "
               "someone in ages..!");
  RX_enable();
  volatile uint8_t *newlineAddr = NULL;
  int lineSize = 0;
  int lineIdx = 0;
  while (1) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      newlineAddr = read_from_buffer();
      get_line_size(newlineAddr);
      get_line_idx();
    }
    if (newlineAddr && *newlineAddr == '\n') {
      RX_disable();

      for (int i = 0; i < lineSize; ++i) {
        UART_Transmit(get_next_char(lineIdx, i));
      }

      RX_enable();
    }
    if (overflowFlag) {
      RX_disable();

      UART_sendstr("Nah, bro. Too long.\nClearing buffer...");
      clear_buffer();
      overflowFlag = 0;
      UART_sendstr("Aite. Send stuff");

      RX_enable();
    }
  }
}
