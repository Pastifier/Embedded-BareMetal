#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <stddef.h>
#include <stdint.h>

#define RB_BUFFER_CAP 1024
#define RB_BUFFER_SIZE 256 // expecting small line sizes.

void UART_sendstr(const char *msg);

void write_to_buffer(uint8_t data);
volatile uint8_t *read_from_buffer(void);
uint8_t get_line_size(volatile uint8_t *newlineAddr);
uint8_t get_line_idx(void);
uint8_t get_idx_value(uint8_t idx);
uint16_t get_char_count(void);
void clear_buffer(void);

#endif // !RINGBUFFER_H
