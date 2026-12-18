#include "ringbuffer.h"
#include "uart.h"
#include <stdint.h>
#include <util/atomic.h>
#include <util/delay.h>

volatile uint8_t overflowFlag = 0;

ISR(USART_RX_vect) {
    write_to_buffer(UDR0);
    // if (get_char_count() > RB_BUFFER_CAP) {
    //     overflowFlag = 1;
    // }
}

int main(void) {
    UART_init();
    RX_disable();
    _delay_ms(2000);
    UART_sendstr("\nSend me something, bro...\nPlease...\nI haven't talked to "
                 "someone in ages..!\n");
    RX_enable();
    volatile uint8_t *newlineAddr = NULL;
    uint8_t nlFound = 0;
    uint8_t lineSize = 0;
    uint8_t lineIdx = 0;
    while (1) {
        _delay_ms(10);
        if (overflowFlag) {
            RX_disable();

            UART_sendstr("\nNah, bro. Too long.\nClearing buffer...\n");
            clear_buffer();
            overflowFlag = 0;
            UART_sendstr("Aite. Send stuff\n");

            RX_enable();
            continue;
        }
        newlineAddr = read_from_buffer();
        nlFound = (newlineAddr && (*newlineAddr == '\n'));
        if (nlFound) {
            lineIdx = get_line_idx();
            lineSize = get_line_size(newlineAddr);
            RX_disable();

            UART_Transmit('\n');
            for (int i = 0; i < lineSize; ++i) {
                UART_Transmit(get_idx_value(lineIdx + i));
            }
            UART_Transmit('\n');

            newlineAddr = NULL;
            lineSize = 0;
            lineIdx = 0;
            RX_enable();
        }
    }
}
