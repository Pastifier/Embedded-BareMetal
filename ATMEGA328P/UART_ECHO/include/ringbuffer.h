#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <stddef.h>
#include <stdint.h>

#define RB_BUFFER_CAP 1024
#define RB_BUFFER_SIZE 512 // expecting small line sizes.

void UART_sendstr(const char *msg);

void write_to_buffer(uint8_t data);
volatile uint8_t *read_from_buffer(void);
int get_line_size(volatile uint8_t *newlineAddr);
int get_line_idx(void);
uint8_t get_next_char(int lineIdx, int i);
int get_char_count(void);
void clear_buffer(void);

#endif // !RINGBUFFER_H
